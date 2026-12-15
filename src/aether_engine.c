#define _GNU_SOURCE

#include "aether_engine.h"
#include "aether_types.h"

static inline void __aether_workers_attr_init(pthread_attr_t *__ae_worker_attr)
{
    pthread_attr_init(__ae_worker_attr);
    pthread_attr_setdetachstate(__ae_worker_attr, PTHREAD_CREATE_JOINABLE);
    pthread_attr_setstacksize(__ae_worker_attr, THREAD_STACK_SIZE);
    pthread_attr_setguardsize(__ae_worker_attr, PAGE_SIZE());
}

static inline void __aether_worker_attr_cleanup(pthread_attr_t *__ae_worker_attr)
{
    pthread_attr_destroy(__ae_worker_attr);
}

static inline int __aether_worker_set_affinity(int __ae_tid)
{
    cpu_set_t __ae_cpuset;
    int __ae_num_cores = MAX_THREADS();
    if (__ae_num_cores < 1)
        return -AETHER_ERR_INVAL;
    
    CPU_ZERO(&__ae_cpuset);
    CPU_SET((__ae_tid % __ae_num_cores), &__ae_cpuset);

    __attribute__((cleanup(__aether_worker_attr_cleanup))) pthread_attr_t __ae_worker_attr;
    pthread_attr_init(&__ae_worker_attr);
    pthread_attr_setaffinity_np(&__ae_worker_attr, sizeof(__ae_cpuset), &__ae_cpuset);

    return (__ae_tid % __ae_num_cores);
}

static inline int __aether_worker_set_ctx(aether_engine_t *__ae_engine, int __ae_tid)
{
    int __ae_cpu_core = 0;

    if (__ae_engine->__ae__worker_affinity) {
        __ae_cpu_core = __aether_worker_set_affinity(__ae_tid);
        if (__ae_cpu_core < 0)
            return -AETHER_ERR_INVAL;
    }

    __ae_engine->__ae_worker_ctxs[__ae_tid] = (aether_worker_ctx_t){
        .cpu_core = __ae_cpu_core,
        .engine = __ae_engine,
        .worker_id = __ae_tid,
        .ops_counter = 0
    };

    return AETHER_OK;
}

int aether_engine_init(aether_engine_t *__ae_engine, aether_worker_fn_t __ae_fn, size_t __ae_nworkers) {
    __ae_engine->__ae_workers     = calloc(__ae_engine->__ae_nworkers, sizeof(pthread_t));
    if (!__ae_engine->__ae_workers)
        return -AETHER_ERR_NOMEM;

    __ae_engine->__ae_worker_ctxs = calloc(__ae_engine->__ae_nworkers, sizeof(aether_worker_ctx_t));
    if (!__ae_engine->__ae_worker_ctxs) 
        return AETHER_ERR_NOMEM;

    __ae_engine->__ae_nworkers = __ae_nworkers;

    __attribute__((cleanup(__aether_worker_attr_cleanup))) pthread_attr_t __ae_worker_attr;
    __aether_workers_attr_init(&__ae_worker_attr);

    for (size_t i = 0; i < __ae_engine->__ae_nworkers; i++) {
        int __ae_s = __aether_worker_set_ctx(__ae_engine, i);
        if (__ae_s < 0)
            goto cleanup;
        __ae_s = pthread_create(&__ae_engine->__ae_workers[i], &__ae_worker_attr, __ae_fn, &__ae_engine->__ae_worker_ctxs[i]);
        if (__ae_s != 0) {
            __ae_s = -AETHER_ERR_NOMEM;
            goto cleanup;
        }
    cleanup:
        aether_engine_cleanup(__ae_engine);
    }
    return AETHER_OK;
}

void aether_engine_cleanup(aether_engine_t *__ae_engine) {
    if (!__ae_engine->__ae_workers) 
        return;

    for (size_t i = 0; i < __ae_engine->__ae_nworkers; i++) {
        if (pthread_join(__ae_engine->__ae_workers[i], NULL) == -ESRCH)
            break;
    }

    free(__ae_engine->__ae_workers); 
    free(__ae_engine->__ae_worker_ctxs);
    __ae_engine->__ae_workers = NULL; 
    __ae_engine->__ae_worker_ctxs = NULL;
    __ae_engine->__ae_nworkers = 0;
}