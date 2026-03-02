#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdalign.h>
#include <stddef.h>
#include <assert.h>
#include <stdint.h>

#include "cc_allocator.h"

struct cc_alloc__block_header
{
    struct cc_alloc__block_header * next;   /* never null */
    uintptr_t size;                         /* always refers to available capacity in ptr */

    alignas(max_align_t) /* padding, */
    unsigned char ptr[];
};

typedef struct  cc_alloc__block_header CC_HEADER;

_Static_assert( alignof(max_align_t) <= alignof(CC_HEADER), "The header data: |next|size|padding does not satisfy alignment requirements" );

//#define CC_BUFFER_CAPACITY (1u<<20) /* ~1MB */
#define CC_BUFFER_CAPACITY (36*4)

static unsigned char m_buffer[ CC_BUFFER_CAPACITY ] = { 0 };

static CC_HEADER __base = { .next = &__base, .size = 0, };

CC_HEADER*m_cc_base  = &__base;

static CC_HEADER *cc_alloc__seek_header(void * ptr);

/*
 * This allocator is based on KnR Chap 8.
 *
 * System invariant: there is always an iterable list of free blocks.
 *
 * When the system needs a block, the allocator shall iterate the list
 * of free blocks and return the first match.
 *
 * A free block matches allocation requirements if its available size
 * is equal or greater than required.
 *
 * Returned address shall comply with alignment requirements.
 *
 * When the system frees a block it is inserted again in the free list.
 *
 * If adjacent blocks are free, blocks are merged into a bigger free chunk.
 */

static inline uintptr_t cc_alloc__sizeof_block(uintptr_t size);
static inline uintptr_t cc_alloc__align_up(uintptr_t size, uintptr_t alignment);
static CC_HEADER *cc_alloc__find_free(uintptr_t size);

extern void *cc_malloc(int size)
{
    const uintptr_t requested_size = cc_alloc__sizeof_block(size);

    CC_HEADER *free_block = cc_alloc__find_free(requested_size);

    CC_HEADER *block;

    if(!free_block)
    {
        /* mimic request a new page with sbrk */
        free_block = (CC_HEADER*) m_buffer;
        memset( m_buffer, 0, sizeof(CC_HEADER) );

        block       = free_block;
        block->size = size;

        m_cc_base->next = free_block;
        block           = free_block;
        block->size     = CC_BUFFER_CAPACITY;
    }

    else
    {
        m_cc_base->next = free_block;
        block           = (CC_HEADER*) (((uintptr_t) free_block) + requested_size);
        block->size     = free_block->size - requested_size;
    }

    block->next = m_cc_base;

    memset(free_block->ptr + size, 0xcc, requested_size - sizeof(CC_HEADER) - size);

    free_block->size = size;

    return ( free_block->ptr );
}

extern void cc_free(void * ptr)
{
    CC_HEADER * center = cc_alloc__seek_header(ptr);

    CC_HEADER * right = (CC_HEADER*) ((uintptr_t) center + cc_alloc__sizeof_block(center->size));

    /* TODO: working */
    (void) right;
}

/*
 * cc_alloc__find_free:
 *
 * Linear search of free blocks satisfying the criteria: `requested_size <= free_block_size`
 *
 * requested_size:
 *          it is the size needed by the client plus the size of metadata from the allocator
 *
 * return:
 *          pointer to a free_block
 *          NULL pointer if requested_size is not available.
 */

static CC_HEADER *cc_alloc__find_free(uintptr_t requested_size)
{
    CC_HEADER *free_block = m_cc_base->next;

    while( free_block != m_cc_base )
    {
        if(requested_size <= free_block->size)
        {
            return( free_block );
        }

        free_block = free_block->next;
    }

    return ( NULL );
}

static CC_HEADER *cc_alloc__seek_header(void * ptr)
{
    const uintptr_t offset = (uintptr_t) ptr - sizeof(CC_HEADER);

    /* TODO: check alignment of offset */

    return ((CC_HEADER*) offset);
}

static inline uintptr_t cc_alloc__align_up(uintptr_t size, uintptr_t alignment)
{
    assert( alignment != 0 );                           /* precond 1: alignment is not 0        */
    assert( (alignment & ( alignment - 1u )) == 0 );    /* precond 2: alignment is a power of 2 */

    return ( size + alignment - 1u ) & ~( alignment - 1 );
}

static inline uintptr_t cc_alloc__sizeof_block(uintptr_t size)
{
    return( cc_alloc__align_up(size + (uintptr_t) sizeof(CC_HEADER), alignof(max_align_t)));
}
