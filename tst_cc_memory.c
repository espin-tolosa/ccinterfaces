#include "cc_memory.h"

int main( void )
{
    int * p = ALLOC(10 * sizeof(int));

    p[ 0 ] = 10;

    return 0;
}
