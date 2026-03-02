#include "cc_c99.h"
#include "cc_memchk.h"

const Except_T Memchk_Failed = { "Allocation Failed" };
const Except_T Memchk_Input  = { "Allocation Inputs" };

#define HTAB_SIZE (2048)
#define NDESCRIPTORS (512)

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

static struct descriptor *dalloc(void *ptr, long size, const char *file, int line);

#define HASH(p,t) ( ( (uintptr_t)(p) >> 3 ) % (sizeof(t)/sizeof((t)[0])) )
#define NALLOC ((4096 + sizeof(max_align_t) - 1) / (sizeof(max_align_t))) * (sizeof(max_align_t))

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

extern void Memchk_free(void *ptr, const char * file, int line)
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

extern void *Memchk_resize(void *ptr, long nbytes, const char *file, int line)
{
    assert(ptr);
    assert(nbytes > 0);

    struct descriptor * p;

    if( ( (uintptr_t) ptr ) % sizeof(max_align_t) != 0 || ( ( p = find(ptr) ) == NULL ) || p->free )
    {
        Except_raise(&Assert_Failed, file, line);
    }

    void * new_ptr = Memchk_alloc(nbytes, file, line);

    #define MIN(a,b) (a)<(b)?(a):(b)

    memcpy(new_ptr, ptr, MIN(nbytes, p->size));

    Memchk_free(ptr, file, line);

    return( new_ptr );
}

extern void *Memchk_calloc(long count, long nbytes, const char * file, int line)
{
    assert(count > 0);
    assert(nbytes > 0 );

    void * ptr = Memchk_alloc(count*nbytes, file, line);

    memset(ptr, 0, count*nbytes);

    return( ptr );
}

extern void *Memchk_alloc(long nbytes, const char * file, int line)
{
    struct descriptor *bp;
    void *ptr;

    RAISE_ASSERT(nbytes > 0, Memchk_Input);

    nbytes = ((nbytes + sizeof(max_align_t) - 1) / (sizeof(max_align_t))) * (sizeof(max_align_t));

    for (bp = freelist.free; bp; bp = bp->free)
    {
        if (bp->size > nbytes)
        {
            bp->size -= nbytes;
            ptr = (char*)bp->ptr +  bp->size;

            if ((bp = dalloc(ptr, nbytes, file, line)) != NULL)
            {
                unsigned h = HASH(ptr, htab);
                bp->link   = htab[h];
                htab[h]    = bp;

                return ( ptr );
            }

            else
            {
                if (!file)
                    RAISE(Memchk_Failed);
                else
                    Except_raise(&Memchk_Failed, file, line);
            }
        }

        if (bp == &freelist)
        {
            struct descriptor *newptr;

            if ((ptr = malloc(nbytes + NALLOC)) == NULL || (newptr = dalloc(ptr, nbytes + NALLOC, __FILE__, __LINE__)) == NULL)
            {
                if (!file)
                    RAISE(Memchk_Failed);
                else
                    Except_raise(&Memchk_Failed, file, line);

            }
        }
    }

    assert( 0 );
    return ( NULL );
}

static struct descriptor *dalloc(void *ptr, long size, const char *file, int line)
{
    static struct descriptor *avail;
    static int nleft;

    if (nleft <= 0)
    {
        avail = malloc(NDESCRIPTORS*sizeof(*avail));
        nleft = NDESCRIPTORS;

        if(!avail)
            return NULL;
    }

    avail->ptr  = ptr;
    avail->size = size;
    avail->file = file;
    avail->line = line;
    avail->free = avail->link = NULL;
    nleft--;

    return ( avail++ );
}
