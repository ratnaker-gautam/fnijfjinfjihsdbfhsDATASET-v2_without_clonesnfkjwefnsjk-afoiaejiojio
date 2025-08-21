//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/resource.h>

struct ram_usage_t {
    uint64_t total;
    uint64_t used;
    uint64_t free;
};

struct ram_usage_t get_memory_usage(void) {
    struct ram_usage_t usage;
    struct rusage r;

    getrusage(RUSAGE_SELF, &r);

    // Convert bytes to megabytes
    usage.total = r.ru_maxrss / 1024;
    usage.used = r.ru_idrss / 1024;
    usage.free = usage.total - usage.used;

    return usage;
}

int main(void) {
    struct ram_usage_t usage;

    usage = get_memory_usage();

    printf("Total RAM: %lu MB\n", usage.total);
    printf("Used RAM: %lu MB\n", usage.used);
    printf("Free RAM: %lu MB\n", usage.free);

    // Simulate some memory usage
    char *buf = malloc(1024 * 1024 * 10);
    if (buf == NULL) {
        fprintf(stderr, "Error allocating memory\n");
        return EXIT_FAILURE;
    }

    // Access memory to ensure it's not paged out
    for (int i = 0; i < 1024 * 1024 * 10; i++) {
        buf[i] = 'a';
    }

    usage = get_memory_usage();

    printf("Total RAM: %lu MB\n", usage.total);
    printf("Used RAM: %lu MB\n", usage.used);
    printf("Free RAM: %lu MB\n", usage.free);

    free(buf);

    return EXIT_SUCCESS;
}