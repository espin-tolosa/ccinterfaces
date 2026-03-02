#include "cc_c99.h"
#include "cc_memory.h"
#include "cc_except.h"

/* ------------------------------------------------------------ */

static void
test_alloc_basic ( void )
{
    int * p = Mem_alloc( sizeof( int ), __FILE__, __LINE__ );

    assert( p != NULL );

    *p = 42;

    assert( *p == 42 );

    Mem_free( p, __FILE__, __LINE__ );

    printf( "test_alloc_basic OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_calloc_zeroed ( void )
{
    size_t n = 128;

    unsigned char * p = Mem_calloc( n, sizeof(unsigned char), __FILE__, __LINE__ );

    assert( p != NULL );

    for ( size_t i = 0; i < n; ++i )
    {
        assert( p[i] == 0 );
    }

    Mem_free( p, __FILE__, __LINE__ );

    printf( "test_calloc_zeroed OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_resize_grow ( void )
{
    int * p = Mem_alloc( 4 * sizeof(int), __FILE__, __LINE__ );

    for ( int i = 0; i < 4; ++i )
    {
        p[i] = i;
    }

    p = Mem_resize( p, 16 * sizeof(int), __FILE__, __LINE__ );

    for ( int i = 0; i < 4; ++i )
    {
        assert( p[i] == i );
    }

    Mem_free( p, __FILE__, __LINE__ );

    printf( "test_resize_grow OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_resize_shrink ( void )
{
    int * p = Mem_alloc( 16 * sizeof(int), __FILE__, __LINE__ );

    for ( int i = 0; i < 16; ++i )
    {
        p[i] = i;
    }

    p = Mem_resize( p, 4 * sizeof(int), __FILE__, __LINE__ );

    for ( int i = 0; i < 4; ++i )
    {
        assert( p[i] == i );
    }

    Mem_free( p, __FILE__, __LINE__ );

    printf( "test_resize_shrink OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_free_null ( void )
{
    Mem_free( NULL, __FILE__, __LINE__ );

    printf( "test_free_null OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_alloc_exception ( void )
{
    int caught = 0;

    TRY
    {
        Mem_alloc( -1, __FILE__, __LINE__ );
    }
    EXCEPT( Mem_Input )
    {
        caught = 1;
    }
    END_TRY;

    assert( caught );

    printf( "test_alloc_exception OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_resize_exception ( void )
{
    int * p = Mem_alloc( sizeof(int), __FILE__, __LINE__ );

    int caught = 0;

    TRY
    {
        Mem_resize( p, -1, __FILE__, __LINE__ );
    }
    EXCEPT( Mem_Input )
    {
        caught = 1;
    }
    END_TRY;

    assert( caught );

    Mem_free( p, __FILE__, __LINE__ );

    printf( "test_resize_exception OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_many_allocations ( void )
{
    const int N = 10000;

    void * ptrs[N];

    for ( int i = 0; i < N; ++i )
    {
        ptrs[i] = Mem_alloc( 32, __FILE__, __LINE__ );
        assert( ptrs[i] != NULL );
    }

    for ( int i = 0; i < N; ++i )
    {
        Mem_free( ptrs[i], __FILE__, __LINE__ );
    }

    printf( "test_many_allocations OK\n" );
}

/* ------------------------------------------------------------ */

int
main ( void )
{
    test_alloc_basic();
    test_calloc_zeroed();
    test_resize_grow();
    test_resize_shrink();
    test_free_null();
    test_alloc_exception();
    test_resize_exception();
    test_many_allocations();

    printf( "\nAll Memory tests passed.\n\n" );

    return 0;
}
