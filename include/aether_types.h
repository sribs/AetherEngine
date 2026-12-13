#ifndef AETHER_ENGINE_CONSTS_H
#define AETHER_ENGINE_CONSTS_H

#include "stdinclude.h"

#define MAX_THREADS() sysconf(_SC_NPROCESSORS_ONLN)
#define THREAD_STACK_SIZE (1UL << 20)
#define PAGE_SIZE() ((size_t)sysconf(_SC_PAGESIZE))
#define CACHE_LINE_SIZE 64

typedef enum {
    AETHER_OK          =  0,
    AETHER_ERR_NOMEM,
    AETHER_ERR_INVAL,
    AETHER_ERR_BUSY,
    AETHER_ERR_TIMEOUT,
    AETHER_ERR_CLOSED,
    AETHER_ERR_NOTFND,
    AETHER_ERR_CORRUPT,
    AETHER_ERR_IO
} aether_status_t;

/* C11 aligned_alloc requires size to be an exact multiple of alignment! */
static inline void *aether_aligned_alloc(size_t align, size_t size) {
    size_t rounded = (size + align - 1u) & ~(align - 1u);
    return aligned_alloc(align, rounded);
}

#endif
