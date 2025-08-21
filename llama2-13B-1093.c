//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define MMAP_SIZE 4096
#define BUFFER_SIZE 1024

void *mmap_buffer;
struct stat mem_usage;

void init_mmap() {
    mmap_buffer = mmap(NULL, MMAP_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mmap_buffer == MAP_FAILED) {
        perror("mmap failed");
        exit(1);
    }
}

void print_mem_usage() {
    struct stat curr_usage;
    stat(NULL, &curr_usage);
    printf("Current Memory Usage: %ld/%ld\n", curr_usage.st_size, curr_usage.st_blocks * 512);
}

void* mmap_malloc(size_t size) {
    void *ptr = NULL;
    size_t remaining = size;
    while (remaining > 0) {
        size_t chunk = remaining > BUFFER_SIZE ? BUFFER_SIZE : remaining;
        ptr = mmap(ptr, chunk, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (ptr == MAP_FAILED) {
            perror("mmap failed");
            exit(1);
        }
        remaining -= chunk;
    }
    return ptr;
}

int main() {
    init_mmap();

    // Allocate memory using mmap_malloc
    void *ptr = mmap_malloc(1024 * 1024);
    if (ptr == NULL) {
        perror("mmap_malloc failed");
        exit(1);
    }

    // Use the allocated memory
    char *str = (char *)ptr;
    strcpy(str, "Hello, world!");

    // Print memory usage
    print_mem_usage();

    // Unmap the memory
    munmap(ptr, 1024 * 1024);

    return 0;
}