#!/bin/bash

set -e

cat > config_atom_scatter_gen.c << 'EOF'
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>

int main( void )
{
    FILE * fp = fopen( "config_atom_scatter.c", "w" );

    assert( fp != NULL );

    srand( (unsigned int) time( NULL ) );

    fprintf( fp, "unsigned long cc_global_atom_scatter[ 256 ] =\n" );
    fprintf( fp, "{\n" );

    for ( int i = 0; i < 256; ++i )
    {
        unsigned long value;

        value  = (unsigned long) rand();
        value <<= 32;
        value |= (unsigned long) rand();

        fprintf( fp, "    %lu", value );

        if ( i != 255 )
        {
            fprintf( fp, "," );
        }

        if ( ( i + 1 ) % 8 == 0 )
        {
            fprintf( fp, "\n" );
        }
        else
        {
            fprintf( fp, " " );
        }
    }

    fprintf( fp, "};\n\n" );

    fclose( fp );

    return EXIT_SUCCESS;
}
EOF

gcc -O0 -Wall -Wextra config_atom_scatter_gen.c -o config_atom_scatter_gen

./config_atom_scatter_gen

gcc -O0 -Wall -Wextra -c config_atom_scatter.c -o cc_atom_scatter.o

rm config_atom_scatter*
