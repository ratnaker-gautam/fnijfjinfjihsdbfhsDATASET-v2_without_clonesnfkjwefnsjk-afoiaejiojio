//Falcon-180B DATASET v1.0 Category: Memory management ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

int main() {
    int *ptr;
    int i;

    ptr = (int *) malloc(SIZE * sizeof(int));

    if (ptr == NULL) {
        printf("Memory could not be allocated.\n");
        exit(0);
    }

    for (i = 0; i < SIZE; i++) {
        ptr[i] = i;
    }

    printf("Original array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");

    realloc_memory(ptr, SIZE * 2);

    printf("Reallocated array:\n");
    for (i = 0; i < SIZE * 2; i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");

    free_memory(ptr);

    return 0;
}

void realloc_memory(int *ptr, int size) {
    int *new_ptr;

    new_ptr = (int *) realloc(ptr, size * sizeof(int));

    if (new_ptr == NULL) {
        printf("Memory could not be reallocated.\n");
        exit(0);
    }

    ptr = new_ptr;
}

void free_memory(int *ptr) {
    free(ptr);
}