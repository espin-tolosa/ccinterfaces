#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <assert.h>

#include "cc_c99.h"
#include "cc_atom.h"


/* ------------------------------------------------------------ */

static void
test_string_basic ( void )
{
    CC_ATOM a = cc_atom_string( "hello" );
    CC_ATOM b = cc_atom_string( "hello" );
    CC_ATOM c = cc_atom_string( "world" );

    assert( a.str == b.str );      /* Interning must deduplicate */
    assert( a.str != c.str );

    assert( cc_atom_length( a ) == 5 );
    assert( cc_atom_length( c ) == 5 );

    printf( "test_string_basic OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_string_explicit_len ( void )
{
    const char s[] = { 'a', 'b', 'c', 'd', 'e' };

    CC_ATOM a = cc_atom_new( s, 5 );
    CC_ATOM b = cc_atom_string( "abcde" );

    assert( a.str == b.str );
    assert( cc_atom_length( a ) == 5 );

    printf( "test_string_explicit_len OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_integer_basic ( void )
{
    CC_ATOM a = cc_atom_int( 0 );
    CC_ATOM b = cc_atom_int( 12345 );
    CC_ATOM c = cc_atom_int( -12345 );

    assert( strcmp( a.str, "0" ) == 0 );
    assert( strcmp( b.str, "12345" ) == 0 );
    assert( strcmp( c.str, "-12345" ) == 0 );

    printf( "test_integer_basic OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_integer_dedup ( void )
{
    CC_ATOM a = cc_atom_int( 42 );
    CC_ATOM b = cc_atom_int( 42 );

    assert( a.str == b.str );   /* Must intern identical ints */

    printf( "test_integer_dedup OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_integer_extremes ( void )
{
    CC_ATOM min_atom = cc_atom_int( LONG_MIN );
    CC_ATOM max_atom = cc_atom_int( LONG_MAX );

    char buf_min[64];
    char buf_max[64];

    snprintf( buf_min, sizeof(buf_min), "%ld", LONG_MIN );
    snprintf( buf_max, sizeof(buf_max), "%ld", LONG_MAX );

    assert( strcmp( min_atom.str, buf_min ) == 0 );
    assert( strcmp( max_atom.str, buf_max ) == 0 );

    printf( "test_integer_extremes OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_many_integers ( void )
{
    for ( long i = -10000; i <= 10000; ++i )
    {
        CC_ATOM a = cc_atom_int( i );

        char buf[64];
        snprintf( buf, sizeof(buf), "%ld", i );

        assert( strcmp( a.str, buf ) == 0 );
    }

    printf( "test_many_integers OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_large_volume ( void )
{
    for ( int i = 0; i < 5000; ++i )
    {
        char buf[32];
        snprintf( buf, sizeof(buf), "key_%d", i );

        CC_ATOM a = cc_atom_string( buf );
        CC_ATOM b = cc_atom_string( buf );

        assert( a.str == b.str );
    }

    printf( "test_large_volume OK\n" );
}

/* ------------------------------------------------------------ */

int
main ( void )
{
    cc_atom_start( 157 );

    test_string_basic();
    test_string_explicit_len();
    test_integer_basic();
    test_integer_dedup();
    test_integer_extremes();
    test_many_integers();
    test_large_volume();

    cc_atom_clean();

    cc_atom_start( 2057 );

    test_string_basic();
    test_string_explicit_len();
    test_integer_basic();
    test_integer_dedup();
    test_integer_extremes();
    test_many_integers();
    test_large_volume();

    cc_atom_clean();

    printf( "\nAll tests passed.\n\n" );

    return 0;
}
