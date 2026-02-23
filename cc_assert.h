#ifndef CC_ASSERT_H
#define CC_ASSERT_H

#ifdef assert
#undef assert
#endif

#ifdef NDEBUG
#define assert(e) ((void)0)
#else
#include "cc_except.h"
extern void (assert)(int e);
#define assert(e) ((void)((e)||(RAISE(Assert_Failed),0)))
#endif
#endif
