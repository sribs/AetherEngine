#ifndef AETHER_ENGINE_WORKER_BOOT_H
#define AETHER_ENGINE_WORKER_BOOT_H

#include "stdinclude.h"
#include "aether_types.h"

typedef struct aether_engine aether_engine_t;

typedef struct aether_worker_ctx {
    int worker_id; /* aether_worker worker_id */
    int cpu_core; /* physical cpu_id */
    uint64_t ops_counter; /* per operations counter */
    aether_engine_t *engine; /*back pointer to aether_engine*/
} aether_worker_ctx_t;

/* Aether Engine */
struct aether_engine {
    /* aether engine workers */
    pthread_t *__ae_workers; /* joinable worker handles */
    aether_worker_ctx_t *__ae_worker_ctxs; /* per-worker context */
    size_t __ae_nworkers; /* number of workers */
    alignas(CACHE_LINE_SIZE) atomic_bool __ae_shutdown_flag; /* cancellation flag */
    pthread_key_t *__ae_tls_arena_key; /* autofree 64KiB TLS arena on exit */
    bool __ae__worker_affinity; /* enable core affinity */
};

// aether engine worker functor
typedef void *(*aether_worker_fn_t)(void *);

/* thread_bootup function */
void *thread_boot(void *arg);

/* worker group initialization */
int aether_engine_init (aether_engine_t *__ae_engine, aether_worker_fn_t __ae_fn, size_t __ae_nworkers);

/* worker group cleanup */
void aether_engine_cleanup(aether_engine_t *__ae_engine);

#endif
