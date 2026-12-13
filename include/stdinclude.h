#ifndef AETHER_ENGINE_INCLUDE_H
#define AETHER_ENGINE_INCLUDE_H

#include <pthread.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdalign.h>
#include <stdbool.h>
#include <string.h>
#include <stdatomic.h>
#include <time.h>
#include <sched.h>
#include <errno.h>

#define autofree __attribute__((cleanup(cleanup_free)))

static inline void cleanup_free(void *ptr)
{
    free(*(void **)ptr);
}


#endif
