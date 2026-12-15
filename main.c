#include "aether_engine.h"
#include "aether_types.h"

void *thread_boot(void *arg)
{
    aether_worker_ctx_t *__ae_ctx = (aether_worker_ctx_t *)arg;
    aether_engine_t *__ae_engine = __ae_ctx->engine;

    while (!atomic_load_explicit(&__ae_engine->__ae_shutdown_flag, memory_order_acquire)) {
        /* perform work here */
        printf("Worker %d on CPU core %d performing work...\n", __ae_ctx->worker_id, __ae_ctx->cpu_core);
        __ae_ctx->ops_counter++;
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    __attribute__((cleanup(aether_engine_cleanup))) aether_engine_t grp;
    grp.__ae__worker_affinity = true; // Enable core affinity
    int status = aether_engine_init(&grp, thread_boot, 4);
    if (status != AETHER_OK) {
        fprintf(stderr, "Failed to init worker_group = %s", strerror(status));
    }
    return status;
}
