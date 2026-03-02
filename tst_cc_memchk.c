#include "cc_c99.h"
#include "cc_memchk.h"
#include "cc_except.h"

/* ------------------------------------------------------------ */

static void
test_alloc_basic ( void )
{
    int * p = Memchk_alloc( sizeof( int ), __FILE__, __LINE__ );

    assert( p != NULL );

    *p = 123;

    assert( *p == 123 );

    Memchk_free( p, __FILE__, __LINE__ );

    printf( "test_alloc_basic OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_calloc_zeroed ( void )
{
    size_t n = 256;

    unsigned char * p = Memchk_calloc( n, sizeof(unsigned char), __FILE__, __LINE__ );

    assert( p != NULL );

    for ( size_t i = 0; i < n; ++i )
    {
        assert( p[i] == 0 );
    }

    Memchk_free( p, __FILE__, __LINE__ );

    printf( "test_calloc_zeroed OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_resize_grow ( void )
{
    int * p = Memchk_alloc( 4 * sizeof(int), __FILE__, __LINE__ );

    for ( int i = 0; i < 4; ++i )
    {
        p[i] = i * 3;
    }

    p = Memchk_resize( p, 16 * sizeof(int), __FILE__, __LINE__ );

    for ( int i = 0; i < 4; ++i )
    {
        assert( p[i] == i * 3 );
    }

    Memchk_free( p, __FILE__, __LINE__ );

    printf( "test_resize_grow OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_resize_shrink ( void )
{
    int * p = Memchk_alloc( 16 * sizeof(int), __FILE__, __LINE__ );

    for ( int i = 0; i < 16; ++i )
    {
        p[i] = i;
    }

    p = Memchk_resize( p, 4 * sizeof(int), __FILE__, __LINE__ );

    for ( int i = 0; i < 4; ++i )
    {
        assert( p[i] == i );
    }

    Memchk_free( p, __FILE__, __LINE__ );

    printf( "test_resize_shrink OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_free_null ( void )
{
    Memchk_free( NULL, __FILE__, __LINE__ );

    printf( "test_free_null OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_double_free_detected ( void )
{
    int * p = Memchk_alloc( sizeof(int), __FILE__, __LINE__ );

    Memchk_free( p, __FILE__, __LINE__ );

    int caught = 0;

    TRY
    {
        Memchk_free( p, __FILE__, __LINE__ );
    }
    EXCEPT( Assert_Failed )
    {
        caught = 1;
    }
    END_TRY;

    assert( caught );

    printf( "test_double_free_detected OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_invalid_pointer_free ( void )
{
    int x;

    int caught = 0;

    TRY
    {
        Memchk_free( &x, __FILE__, __LINE__ );
    }
    EXCEPT( Assert_Failed )
    {
        caught = 1;
    }
    END_TRY;

    assert( caught );

    printf( "test_invalid_pointer_free OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_alloc_input_exception ( void )
{
    int caught = 0;

    TRY
    {
        Memchk_alloc( -10, __FILE__, __LINE__ );
    }
    EXCEPT( Memchk_Input )
    {
        caught = 1;
    }
    END_TRY;

    assert( caught );

    printf( "test_alloc_input_exception OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_many_allocations ( void )
{
    const int N = 10000;

    void * ptrs[N];

    for ( int i = 0; i < N; ++i )
    {
        ptrs[i] = Memchk_alloc( 64, __FILE__, __LINE__ );

        assert( ptrs[i] != NULL );
    }

    for ( int i = 0; i < N; ++i )
    {
        Memchk_free( ptrs[i], __FILE__, __LINE__ );
    }

    printf( "test_many_allocations OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_alignment_guard ( void )
{
    char * p = Memchk_alloc( 32, __FILE__, __LINE__ );

    int caught = 0;

    TRY
    {
        Memchk_free( p + 1, __FILE__, __LINE__ );
    }
    EXCEPT( Assert_Failed )
    {
        caught = 1;
    }
    END_TRY;

    assert( caught );

    Memchk_free( p, __FILE__, __LINE__ );

    printf( "test_alignment_guard OK\n" );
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
    test_double_free_detected();
    test_invalid_pointer_free();
    test_alloc_input_exception();
    test_many_allocations();
    test_alignment_guard();

    printf( "\nAll Memchk tests passed.\n\n" );

    return 0;
}
