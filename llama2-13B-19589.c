//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/types.h>

#define BUFFER_SIZE 4096

struct mem_region {
    void *base;
    size_t size;
};

struct mem_info {
    size_t total;
    size_t used;
    struct mem_region reserved[16];
};

struct mem_info mem_info;

void init_mem_info() {
    memset(&mem_info, 0, sizeof(struct mem_info));
}

void scan_mem() {
    size_t i, j;
    size_t total = 0;

    for (i = 0; i < 16; i++) {
        struct mem_region *region = &mem_info.reserved[i];

        region->base = mmap(NULL, region->size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (region->base == MAP_FAILED) {
            perror("mmap");
            continue;
        }

        region->size = syscall(SYS_mmap, region->base, region->size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (region->size == -1) {
            perror("mmap");
            munmap(region->base, region->size);
            region->base = NULL;
            continue;
        }

        total += region->size;
        mem_info.total += region->size;
        mem_info.used += region->size;

        printf("Scanned memory region %p - %p (%zu bytes)\n", region->base, region->base + region->size, region->size);
    }

    printf("Total memory: %zu bytes\n", total);
    printf("Used memory: %zu bytes\n", mem_info.used);
}

int main() {
    init_mem_info();

    while (1) {
        scan_mem();
        usleep(100000);
    }

    return 0;
}