#include "cc_assert.h"

const Except_T Assert_Failed = { "Assert failed" };

void (assert)(int e)
{
    if(!e)
        RAISE(Assert_Failed);
}
