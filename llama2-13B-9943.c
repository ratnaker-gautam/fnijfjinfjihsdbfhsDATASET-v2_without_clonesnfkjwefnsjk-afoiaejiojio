//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/sysctl.h>

#define MEMORY_PAGE_SIZE 4096
#define BUFFER_SIZE 1024

struct mem_region {
    void *base;
    size_t size;
};

static struct mem_region mem_regions[10];
static int num_regions = 0;

void init_mem_regions() {
    size_t total_mem = sysconf(_SC_PHYS_PAGES);
    size_t page_count = total_mem / MEMORY_PAGE_SIZE;
    for (size_t i = 0; i < page_count; i++) {
        void *base = mmap(NULL, MEMORY_PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE, -1, i * MEMORY_PAGE_SIZE);
        if (base == MAP_FAILED) {
            perror("mmap failed");
            exit(EXIT_FAILURE);
        }
        struct mem_region *region = &mem_regions[num_regions];
        region->base = base;
        region->size = MEMORY_PAGE_SIZE;
        num_regions++;
    }
}

void print_mem_usage() {
    for (int i = 0; i < num_regions; i++) {
        struct mem_region *region = &mem_regions[i];
        printf("%p - %zu\n", region->base, region->size);
    }
}

int main() {
    init_mem_regions();

    while (1) {
        print_mem_usage();
        usleep(100000);
    }

    return 0;
}