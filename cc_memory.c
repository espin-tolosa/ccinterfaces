#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>

#include "cc_memory.h"

extern const Except_T Mem_Failed = { "Allocation Failed" };
#if 0
extern void *Mem_alloc(long nbytes, const char * file, int line )
{
    void *ptr;

    assert(nbytes > 0);

    ptr = malloc(nbytes);

    if(ptr == NULL)
    {
        if (file == NULL)
        {
            RAISE(Mem_Failed);
        }

        else
        {
            Except_raise(&Mem_Failed, file, line);
        }
    }

    return (ptr);
}

extern void *Mem_calloc(long count, long nbytes, const char * file, int line)
{
    void *ptr;

    assert(count  > 0);
    assert(nbytes > 0);

    ptr = calloc(count, nbytes);

    if(ptr == NULL)
    {
        if (file == NULL)
        {
            RAISE(Mem_Failed);
        }

        else
        {
            Except_raise(&Mem_Failed, file, line);
        }
    }

    return (ptr);
}

extern void Mem_free(void *ptr, const char * file, int line)
{
    (void) file;
    (void) line;

    if(ptr != NULL)
    {
        free(ptr);
    }

}

extern void *Mem_resize(void *ptr, long nbytes, const char *file, int line)
{
    assert(ptr);
    assert(nbytes > 0);

    void * tmp = realloc(ptr, nbytes); /* caller owns original ptr value */

    if(tmp == NULL) /* if realloc fails returns NULL, and ptr is not released */
    {
        free(ptr);

        if (file == NULL)
        {
            RAISE(Mem_Failed);
        }

        else
        {
            Except_raise(&Mem_Failed, file, line);
        }
    }

    return (tmp);
}
#endif
#define ENABLE_MEMCHK

#ifdef ENABLE_MEMCHK

extern void *Mem_alloc(long nbytes, const char * file, int line);
extern void *Mem_calloc(long count, long nbytes, const char * file, int line);
extern void  Mem_free(void *ptr, const char * file, int line);
extern void *Mem_resize(void *ptr, long nbytes, const char *file, int line);

#define HTAB_SIZE (2048)

static struct descriptor
{
    struct descriptor *free;    /* circular linked list of freed blocks, points to next element of the circular list */
    struct descriptor *link;    /* linear linked list for all entries of a single htab, last element is NULL */

    const void *ptr;            /* address allocated block */
    long size;

    const char *file;           /* file coordinate for debug */
    int line;                   /* line coordinate for debug */
} * htab[ HTAB_SIZE ];

static struct descriptor freelist = { .free = &freelist, /* .link = NULL, . ptr = NULL, .size = 0, .file = NULL, .line = 0, */ };

#define HASH(p,t) ( ( (uintptr_t)(p) >> 3 ) % (sizeof(t)/sizeof((t)[0])) )

/*
 * find descriptor by address to allocated memory:
 *
 * Given an address, find searches for its descriptor. It returns either a
 * pointer to the descriptor or the null pointer:
 */

static struct descriptor *find(const void *ptr)
{
    struct descriptor *p = htab[ HASH(ptr, htab) ];

    while( ( p != NULL ) && ( p->ptr != ptr ) )
    {
        p = p->link;
    }

    return ( p );
}

extern void Mem_free(void *ptr, const char * file, int line)
{
    if( ptr != NULL )
    {
        struct descriptor * p;

        if( ( (uintptr_t) ptr ) % sizeof(max_align_t) != 0 || ( ( p = find(ptr) ) == NULL ) || p->free )
        {
            Except_raise(&Assert_Failed, file, line);
        }

        p->free         = freelist.free;
        freelist.free   = p;
    }
}

extern void *Mem_resize(void *ptr, long nbytes, const char *file, int line)
{
    assert(ptr);
    assert(nbytes > 0);

    struct descriptor * p;

    if( ( (uintptr_t) ptr ) % sizeof(max_align_t) != 0 || ( ( p = find(ptr) ) == NULL ) || p->free )
    {
        Except_raise(&Assert_Failed, file, line);
    }

    void * new_ptr = Mem_alloc(nbytes, file, line);

    #define MIN(a,b) (a)<(b)?(a):(b)

    memcpy(new_ptr, ptr, MIN(nbytes, p->size));

    Mem_free(ptr, file, line);

    returm(new_ptr);
}

extern void *Mem_calloc(long count, long nbytes, const char * file, int line)
{
    assert(count > 0);
    assert(nbytes > 0 );

    void * ptr = Mem_calloc(count, nbytes, file, line);

    memset(ptr, 0, count*nbytes);

    return( ptr );
}

extern void *Mem_calloc(long count, long nbytes, const char * file, int line)
{
    assert(count > 0);
    assert(nbytes > 0 );

    void * ptr = Mem_calloc(count, nbytes, file, line);

    memset(ptr, 0, count*nbytes);

    return( ptr );
}

#endif
