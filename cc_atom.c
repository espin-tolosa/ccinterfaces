
#include <stdio.h>
#include <stddef.h>
#include <limits.h>

#include "cc_c99.h"
#include "cc_atom.h"

extern unsigned long cc_global_atom_scatter[ 256 ];

typedef unsigned long HASH;

static struct cc_atom_node
{
    struct cc_atom_node * link;
    size_t len;
    HASH   hash;
    char str[];
} ** m_buckets = NULL;

static size_t m_bucket_len = 0;

#define NELEMS(x) ((sizeof(x))/(sizeof((x)[0])))

static struct cc_atom_node *    cc_atom_alloc               ( const char * str, size_t len, HASH hash );
static void                     cc_atom_insert_bucket_head  ( struct cc_atom_node * node, size_t hash );
static struct cc_atom_node *    cc_atom_find_str            ( HASH hash, const char * str, size_t len );
static struct cc_atom_node *    cc_atom_find_atom           ( CC_ATOM atom );
static HASH                     cc_atom_hash                ( const char * str, size_t len );

extern CC_ATOM cc_atom_new( const char * str, size_t len )
{
    assert( str != NULL );

    const HASH hash             = cc_atom_hash( str, len );
    struct cc_atom_node * ret   = cc_atom_find_str( hash, str, len );
    const bool is_atom          = ( ret != NULL );

    if( !is_atom )
    {
        ret = cc_atom_alloc( str, len, hash );

        cc_atom_insert_bucket_head( ret, hash );
    }

    else
    {
        /* NOP: if is_atom the just return it */
    }

    return ( (CC_ATOM) { .str = ret->str } );
}

extern CC_ATOM cc_atom_string ( const char * str )
{
    assert( str != NULL );

    const size_t len = strlen( str );

    return ( cc_atom_new( str, len ) );
}

extern size_t cc_atom_length ( CC_ATOM atom )
{
    assert( atom.str != NULL );

    return ( cc_atom_find_atom ( atom )->len );
}

extern CC_ATOM cc_atom_int ( long n )
{
    #define  SAFE_STR_INT_SIZE ( sizeof(n) * 8 /* NBITS_IN_A_BYTE */ * 2 /* SECURITY_FACTOR */ )
    char str_int[ SAFE_STR_INT_SIZE ] = { '\0' };
    #undef   SAFE_STR_INT_SIZE

    unsigned long abs_n;

    if( n == LONG_MIN )
    {
        abs_n = ( (unsigned long) LONG_MAX ) + 1UL;
    }

    else if( n < 0 )
    {
        abs_n = (unsigned long) (-n);
    }

    else
    {
        abs_n = (unsigned long) (+n);
    }

    char * s = &str_int[ NELEMS(str_int) ];

    do
    {
        --s;

        *s = (char) ( ( (int) '0' ) + ( (int) ( abs_n % 10UL ) ) );

        abs_n = abs_n / 10UL;

    } while( ( abs_n != 0 ) && ( s != str_int ) );

    assert( s != str_int );

    if( n < 0 )
    {
        --s;

        *s = '-';
    }

    return cc_atom_new( s, &str_int[ NELEMS(str_int) ] - s );
}

extern void
cc_atom_debug ( void )
{
    size_t total_bytes = 0;
    size_t total_atoms = 0;

    for ( size_t i = 0; i < m_bucket_len; ++i )
    {
        struct cc_atom_node * p = m_buckets[ i ];

        if ( p == NULL )
        {
            continue;
        }

        printf( "bucket[ %zu ] = ", i );

        while ( p != NULL )
        {
            size_t alloc_size;

            alloc_size = sizeof( *p ) + p->len + 1;

            total_bytes += alloc_size;
            total_atoms++;

            printf( "\"%s\"", p->str );

            if ( p->link != NULL )
            {
                printf( " -> " );
            }

            p = p->link;
        }

        printf( "\n" );
    }

    printf( "\n" );
    printf( "Total atoms       : %zu\n", total_atoms );
    printf( "Total bytes alloc : %zu\n", total_bytes );
}

static struct cc_atom_node *
cc_atom_alloc ( const char * str, size_t len, HASH hash )
{
    struct cc_atom_node * ret;

    ret = malloc( sizeof( struct cc_atom_node ) + len + 1Ull );

    assert( ret != NULL );

    ret->len  = len;
    ret->hash = hash;
    ret->link = NULL;

    memcpy( ret->str, str, len );
    ret->str[ len ] = '\0';

    return ( ret );
}

static void
cc_atom_insert_bucket_head ( struct cc_atom_node * node, size_t hash )
{
    assert( node != NULL );
    assert( hash < m_bucket_len );

    node->link        = m_buckets[ hash ];
    m_buckets[ hash ] = node;
}

static struct cc_atom_node *
cc_atom_find_str ( HASH hash, const char * str, size_t len )
{
    struct cc_atom_node * atom;

    assert( str != NULL );
    assert( hash < m_bucket_len );

    for ( atom = m_buckets[ hash ]; atom != NULL; atom = atom->link )
    {
        if ( ( atom->hash == hash ) && ( atom->len  == len ) )
        {
            if ( memcmp( atom->str, str, len ) == 0 )
            {
                return atom;
            }
        }
    }

    return NULL;
}

/*
 * cc_atom_find_atom:
 *
 * shall be called with an atom previously created with cc_atom_new, not a simple string.
 */

static struct cc_atom_node *
cc_atom_find_atom ( CC_ATOM atom )
{
    assert( atom.str != NULL );

    return ( (struct cc_atom_node *) ((char *)atom.str - offsetof(struct cc_atom_node, str)) );
}

static HASH
cc_atom_hash ( const char * str, size_t len )
{
    HASH hash = 0;

    assert( str != NULL );

    for ( size_t i = 0; i < len; ++i )
    {
        hash = ( hash << 1 ) + cc_global_atom_scatter[ (unsigned char) str[ i ] ];
    }

    assert( m_bucket_len != 0 );

    return ( hash % m_bucket_len );
}

void
cc_atom_start ( int hint )
{
    int len;

    if( ( 0 < hint ) && ( hint <= 2048 ) )
    {
        len = hint;
    }

    else
    {
        len = 2048;
    }

    m_buckets = calloc( len, sizeof(struct cc_atom_node *) );

    assert( m_buckets != NULL );

    m_bucket_len = len;
}

void
cc_atom_clean ( void )
{
    for ( size_t i = 0; i < m_bucket_len; ++i )
    {
        struct cc_atom_node * curr = m_buckets[ i ];
        struct cc_atom_node * next;

        while( curr != NULL  )
        {
            next = curr->link;

            memset( curr, 0, ( sizeof( struct cc_atom_node ) + curr->len + 1Ull ) );

            free( curr );

            curr = next;
        }
    }

    memset( m_buckets, 0, m_bucket_len * sizeof(struct cc_atom_node *) );

    free( m_buckets );

    m_bucket_len = 0;
}
