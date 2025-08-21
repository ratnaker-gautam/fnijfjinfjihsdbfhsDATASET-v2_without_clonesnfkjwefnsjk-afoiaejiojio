//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/mman.h>
#include <sys/resource.h>

#define MAX_HEAP_SIZE (1024 * 1024 * 10)
#define MMAP_SIZE (1024 * 1024)

struct heap {
    void *base;
    size_t size;
    size_t capacity;
};

void *malloc_aligned(size_t size, size_t align) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        return NULL;
    }
    size_t remainder = (size + align - 1) % align;
    if (remainder > 0) {
        ptr = realloc(ptr, size + remainder);
        if (ptr == NULL) {
            free(ptr);
            return NULL;
        }
    }
    return ptr;
}

void *mmap_aligned(size_t size, size_t align) {
    void *ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (ptr == MAP_FAILED) {
        return NULL;
    }
    size_t remainder = (size + align - 1) % align;
    if (remainder > 0) {
        char *new_ptr = realloc(ptr, size + remainder);
        if (new_ptr == NULL) {
            munmap(ptr, size);
            return NULL;
        }
        ptr = new_ptr;
    }
    return ptr;
}

void free_aligned(void *ptr, size_t size, size_t align) {
    if (ptr != NULL) {
        size_t remainder = (size + align - 1) % align;
        if (remainder > 0) {
            char *new_ptr = realloc(ptr, size - remainder);
            if (new_ptr == NULL) {
                munmap(ptr, size);
            } else {
                ptr = new_ptr;
            }
        }
        free(ptr);
    }
}

int main(void) {
    struct heap heap;
    heap.base = NULL;
    heap.size = 0;
    heap.capacity = 0;

    void *ptr = malloc_aligned(MMAP_SIZE, 4096);
    if (ptr == NULL) {
        printf("Failed to allocate memory\n");
        return 1;
    }

    heap.base = ptr;
    heap.size = MMAP_SIZE;
    heap.capacity = MMAP_SIZE;

    while (1) {
        // Get the current memory usage
        struct rusage usage;
        getrusage(RUSAGE_SELF, &usage);
        size_t resident_set_size = usage.ru_maxrss;

        // Calculate the allocated and freed memory
        size_t allocated = heap.size - heap.capacity;
        size_t freed = 0;
        for (size_t i = 0; i < heap.capacity; i += 4096) {
            size_t remainder = (i + 4096 - 1) % 4096;
            if (remainder > 0) {
                freed += 4096 - remainder;
            }
        }

        // Print the memory usage
        printf("Memory usage: resident set size=%zu, allocated=%zu, freed=%zu\n",
               resident_set_size, allocated, freed);

        // Check if the heap is full
        if (heap.size >= heap.capacity) {
            printf("Heap is full, allocating more memory...\n");
            void *new_ptr = mmap_aligned(MAX_HEAP_SIZE, 4096);
            if (new_ptr == NULL) {
                printf("Failed to allocate more memory\n");
                break;
            }
            heap.base = new_ptr;
            heap.size = MAX_HEAP_SIZE;
            heap.capacity += MAX_HEAP_SIZE;
        }

        // Free unused memory
        for (size_t i = 0; i < heap.capacity; i += 4096) {
            size_t remainder = (i + 4096 - 1) % 4096;
            if (remainder > 0) {
                free_aligned(heap.base + i, 4096, 4096);
            }
        }

        // Sleep for a bit
        sleep(1);
    }

    return 0;
}