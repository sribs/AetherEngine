#include "aether_engine.h"
#include "aether_types.h"

int main(int argc, char *argv[])
{
    __attribute__((cleanup(aether_engine_cleanup))) aether_engine_t grp;
    int status = aether_engine_init(&grp, 4);
    if (status != AETHER_OK) {
        fprintf(stderr, "Failed to init worker_group = %s", strerror(status));
    }
    return status;
}
