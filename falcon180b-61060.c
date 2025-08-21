//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>

#define HEAP_SIZE 1024 * 1024 * 10 // 10MB

// Global variables
unsigned char *heap;
unsigned int heap_size;
unsigned int used_memory;

void init_heap() {
    heap = (unsigned char *)malloc(HEAP_SIZE);
    if (heap == NULL) {
        printf("Error: Failed to allocate heap memory.\n");
        exit(1);
    }
    heap_size = HEAP_SIZE;
    used_memory = 0;
    memset(heap, 0, HEAP_SIZE);
}

void *my_malloc(unsigned int size) {
    void *ptr;
    if (used_memory + size > heap_size) {
        printf("Error: Out of memory.\n");
        exit(1);
    }
    ptr = heap + used_memory;
    used_memory += size;
    return ptr;
}

void my_free(void *ptr) {
    if (ptr < heap || ptr >= heap + heap_size) {
        printf("Error: Invalid pointer.\n");
        exit(1);
    }
    used_memory -= *(unsigned int *)ptr;
}

int main() {
    init_heap();

    int i;
    for (i = 0; i < 100; i++) {
        char *str = my_malloc(10);
        sprintf(str, "String %d", i);
        printf("Allocated %d bytes for string '%s'\n", 10, str);
    }

    for (i = 0; i < 50; i++) {
        my_free(my_malloc(10));
        printf("Freed 10 bytes\n");
    }

    return 0;
}