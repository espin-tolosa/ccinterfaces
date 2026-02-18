#ifndef ONCE__CC_ATOM_H
#define ONCE__CC_ATOM_H

#include <stddef.h>

typedef struct { const char * str; } CC_ATOM;

extern void     cc_atom_start  ( int hint );
extern void     cc_atom_clean  ( void );

extern CC_ATOM  cc_atom_new    ( const char * str, size_t len );

extern CC_ATOM  cc_atom_string ( const char * str );
extern size_t   cc_atom_length ( CC_ATOM atom );
extern CC_ATOM  cc_atom_int    ( long n );
extern void     cc_atom_debug  ( void );

#endif
