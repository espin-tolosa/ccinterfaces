#include "cc_c99.h"
#include "cc_memory.h"

const Except_T Mem_Failed = { "Allocation Failed" };
const Except_T Mem_Input  = { "Allocation Inputs" };

extern void *Mem_alloc(long nbytes, const char * file, int line )
{
    void *ptr;

    RAISE_ASSERT(nbytes > 0, Mem_Input);

    ptr = malloc(nbytes);

    if(!ptr)
    {
        if (!file)
            RAISE(Mem_Failed);
        else
            Except_raise(&Mem_Failed, file, line);
    }

    return (ptr);
}

extern void *Mem_calloc(long count, long nbytes, const char * file, int line)
{
    void *ptr;

    RAISE_ASSERT(count  > 0, Mem_Input);
    RAISE_ASSERT(nbytes > 0, Mem_Input);

    ptr = calloc(count, nbytes);

    if(!ptr)
    {
        if (!file)
            RAISE(Mem_Failed);
        else
            Except_raise(&Mem_Failed, file, line);
    }

    return (ptr);
}

extern void Mem_free(void *ptr, const char * file, int line)
{
    (void) file;
    (void) line;

    if(ptr)
        free(ptr);
}

extern void *Mem_resize(void *ptr, long nbytes, const char *file, int line)
{
    assert(ptr);

    RAISE_ASSERT(nbytes > 0, Mem_Input);

    void * tmp = realloc(ptr, nbytes);

    if(!tmp)
    {
        free(ptr);

        if (!file)
            RAISE(Mem_Failed);
        else
           Except_raise(&Mem_Failed, file, line);
    }

    return (tmp);
}
