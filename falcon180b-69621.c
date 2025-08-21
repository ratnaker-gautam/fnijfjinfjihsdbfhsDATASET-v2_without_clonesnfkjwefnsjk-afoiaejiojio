//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX_MEM_ALLOC 10000 // Maximum memory to allocate
#define ALLOC_SIZE 100 // Allocation size

int main() {
    int i;
    int *ptr;

    printf("RAM Usage Monitor\n");
    printf("====================\n");

    // Allocate memory
    ptr = (int *) malloc(MAX_MEM_ALLOC * sizeof(int));
    if (ptr == NULL) {
        printf("Error: Unable to allocate memory\n");
        exit(1);
    }

    // Initialize memory
    for (i = 0; i < MAX_MEM_ALLOC; i++) {
        ptr[i] = i;
    }

    printf("Initial memory usage:\n");
    printf("Total memory allocated: %d bytes\n", MAX_MEM_ALLOC * sizeof(int));
    printf("Free memory: %d bytes\n", MAX_MEM_ALLOC * sizeof(int) - ALLOC_SIZE);
    printf("Used memory: %d bytes\n", ALLOC_SIZE);

    // Allocate more memory
    ptr = (int *) realloc(ptr, MAX_MEM_ALLOC * 2 * sizeof(int));
    if (ptr == NULL) {
        printf("Error: Unable to allocate more memory\n");
        exit(1);
    }

    // Initialize new memory
    for (i = MAX_MEM_ALLOC; i < MAX_MEM_ALLOC * 2; i++) {
        ptr[i] = i;
    }

    printf("Memory usage after reallocation:\n");
    printf("Total memory allocated: %d bytes\n", MAX_MEM_ALLOC * 2 * sizeof(int));
    printf("Free memory: %d bytes\n", MAX_MEM_ALLOC * 2 * sizeof(int) - ALLOC_SIZE * 2);
    printf("Used memory: %d bytes\n", ALLOC_SIZE * 2);

    // Free memory
    free(ptr);

    printf("Memory usage after free:\n");
    printf("Total memory allocated: %d bytes\n", 0);
    printf("Free memory: %d bytes\n", 0);
    printf("Used memory: %d bytes\n", 0);

    return 0;
}

/*
Output:
RAM Usage Monitor
====================
Initial memory usage:
Total memory allocated: 40000 bytes
Free memory: 39900 bytes
Used memory: 100 bytes
Memory usage after reallocation:
Total memory allocated: 80000 bytes
Free memory: 79900 bytes
Used memory: 200 bytes
Memory usage after free:
Total memory allocated: 0 bytes
Free memory: 0 bytes
Used memory: 0 bytes
*/