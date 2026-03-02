#include "cc_c99.h"
#include "cc_allocator.h"

struct cc_alloc__block_header
{
    struct cc_alloc__block_header * next;   /* never null */
    uintptr_t size;                         /* always refers to available capacity in ptr */

    alignas(max_align_t) /* padding, */
    unsigned char ptr[];
};

typedef struct  cc_alloc__block_header CC_HEADER;

extern CC_HEADER*m_cc_base;

static void cc_alloc__debug_print_free_list ( void );

int main( void )
{
    int * i0 = cc_malloc( sizeof(int) );
    cc_alloc__debug_print_free_list();

    *i0 = INT32_MAX;

    int * i1 = cc_malloc( sizeof(int) );

    *i1 = INT32_MIN;

    cc_alloc__debug_print_free_list();

    return 0;
}

static void cc_alloc__debug_print_free_list ( void )
{
    printf ( "---- free list ----\n" );

    CC_HEADER *iter = m_cc_base;

    do
    {
        if(iter == m_cc_base)
        {
            printf("block=<root>\n");
        }

        else
        {
            printf (
                "block=%p size=%zu next=%p\n",
                (void *) iter,
                (size_t) iter->size,
                iter->next == m_cc_base ? NULL : iter->next
            );
        }

        iter = iter->next;
    }

    while( iter != m_cc_base );

    printf ( "-------------------\n" );
}

#if 0
extern void *cc_malloc(int size)
{
    const uintptr_t full_size = cc_alloc__sizeof_block(size);

    CC_HEADER * block = cc_alloc__find_free(full_size);

    if (!block/*full_size > block->size*//* || full_size > m_free_root->size */)
    {
        assert(!"No free space");
        /* TODO: reserve a new page */
    }

    CC_HEADER *remaining_free = (CC_HEADER*) ( ( (uintptr_t) block ) + full_size );

    /*
     * remaining_free
     */

    remaining_free->next    = m_root->next;
    remaining_free->size    = block->size - full_size;
    m_root->next            = remaining_free;

    block->size             = full_size;

    return( block->ptr );
}

int main ( void ) __attribute__ (( weak ));

int main( void )
{
    while(cc_malloc(10000))
    {
        cc_alloc__debug_print_free_list();
    }

    return 0;
}

static void cc_alloc__debug_print_free_list ( void )
{
    printf ( "---- free list ----\n" );

    CC_HEADER *iter = m_root;

    do
    {
        printf (
            "block=%p size=%zu next=%p\n",
            (void *) iter,
            (size_t) iter->size,
            iter->next == m_root ? NULL : iter->next
        );

        iter = iter->next;
    }
    while( iter != m_root );

    printf ( "-------------------\n" );
}
#endif
