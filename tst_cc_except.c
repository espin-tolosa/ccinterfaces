#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "cc_except.h"
#include "cc_assert.h"

/* ------------------------------------------------------------ */

static const Except_T E1 = { "E1" };
static const Except_T E2 = { "E2" };

/* ------------------------------------------------------------ */

static void
test_basic_raise ( void )
{
    volatile int caught = 0;

    TRY
        RAISE( E1 );
    EXCEPT( E1 )
        caught = 1;
    END_TRY;

    assert( caught == 1 );

    printf( "test_basic_raise OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_no_exception ( void )
{
    volatile int ran = 0;

    TRY
        ran = 1;
    EXCEPT( E1 )
        ran = 0;
    END_TRY;

    assert( ran == 1 );

    printf( "test_no_exception OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_else_clause ( void )
{
    volatile int else_hit = 0;

    TRY
        RAISE( E2 );
    EXCEPT( E1 )
        assert( 0 );
    ELSE
        else_hit = 1;
    END_TRY;

    assert( else_hit == 1 );

    printf( "test_else_clause OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_finally_runs ( void )
{
    volatile int finally_hit = 0;

    TRY
        RAISE( E1 );
    EXCEPT( E1 )
        ;
    FINALLY
        finally_hit = 1;
    END_TRY;

    assert( finally_hit == 1 );

    printf( "test_finally_runs OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_nested_try ( void )
{
    volatile int inner = 0;
    volatile int outer = 0;

    TRY
        TRY
            RAISE( E1 );
        EXCEPT( E1 )
            inner = 1;
        END_TRY;

        outer = 1;

    END_TRY;

    assert( inner == 1 );
    assert( outer == 1 );

    printf( "test_nested_try OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_reraise ( void )
{
    volatile int outer = 0;

    TRY
        TRY
            RAISE( E1 );
        EXCEPT( E1 )
            RERAISE;
        END_TRY;
    EXCEPT( E1 )
        outer = 1;
    END_TRY;

    assert( outer == 1 );

    printf( "test_reraise OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_assert_failure ( void )
{
    volatile int caught = 0;

    TRY
        assert( 0 );
    EXCEPT( Assert_Failed )
        caught = 1;
    END_TRY;

    assert( caught == 1 );

    printf( "test_assert_failure OK\n" );
}

/* ------------------------------------------------------------ */

static void
test_assert_success ( void )
{
    volatile int reached = 0;

    TRY
        assert( 1 );
        reached = 1;
    EXCEPT( Assert_Failed )
        assert( 0 );
    END_TRY;

    assert( reached == 1 );

    printf( "test_assert_success OK\n" );
}

/* ------------------------------------------------------------ */

int
main ( void )
{
    test_basic_raise();
    test_no_exception();
    test_else_clause();
    test_finally_runs();
    test_nested_try();
    test_reraise();
    test_assert_failure();
    test_assert_success();

    printf( "\nAll Except tests passed.\n\n" );

    return 0;
}
