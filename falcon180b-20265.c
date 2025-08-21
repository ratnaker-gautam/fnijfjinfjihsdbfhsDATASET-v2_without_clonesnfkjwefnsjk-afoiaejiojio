//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

int main() {
    int *ptr;
    int i;

    // Allocate memory for 10 integers
    ptr = (int*) malloc(10 * sizeof(int));

    // Check if memory allocation was successful
    if (ptr == NULL) {
        printf("Memory allocation failed\n");
        exit(0);
    }

    // Initialize the allocated memory
    for (i = 0; i < 10; i++) {
        *(ptr + i) = i;
    }

    // Print the initialized memory
    for (i = 0; i < 10; i++) {
        printf("%d ", *(ptr + i));
    }
    printf("\n");

    // Reallocate memory for 20 integers
    ptr = (int*) realloc(ptr, 20 * sizeof(int));

    // Check if memory reallocation was successful
    if (ptr == NULL) {
        printf("Memory reallocation failed\n");
        exit(0);
    }

    // Initialize the reallocated memory
    for (i = 10; i < 20; i++) {
        *(ptr + i) = i;
    }

    // Print the reallocated memory
    for (i = 0; i < 20; i++) {
        printf("%d ", *(ptr + i));
    }
    printf("\n");

    // Free the allocated memory
    free(ptr);

    return 0;
}