#ifndef ONCE__CC_ALLOCATOR_H
#define ONCE__CC_ALLOCATOR_H

extern void *cc_malloc(int size);
extern void  cc_free(void *ptr);
extern void *cc_resize(void *ptr, int new_size);

#endif
