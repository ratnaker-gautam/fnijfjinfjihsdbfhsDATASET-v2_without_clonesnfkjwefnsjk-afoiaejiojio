//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Sherlock Holmes' Mysterious Case of Memory Management

int main() {
    int *ptr;
    int size = 0;

    printf("Welcome to Sherlock Holmes' Mysterious Case of Memory Management!\n");
    printf("In this adventure, you will be managing memory like a true detective.\n");

    // Allocate memory for the first time
    ptr = (int *) malloc(MAX_SIZE * sizeof(int));
    if (ptr == NULL) {
        printf("Error: Unable to allocate memory.\n");
        return 1;
    }

    // Fill the memory with some data
    for (int i = 0; i < MAX_SIZE; i++) {
        ptr[i] = i;
    }

    // Print the initial memory content
    printf("\nInitial Memory Content:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");

    // Resize the memory
    size = MAX_SIZE * 2;
    ptr = (int *) realloc(ptr, size * sizeof(int));
    if (ptr == NULL) {
        printf("Error: Unable to reallocate memory.\n");
        return 1;
    }

    // Fill the new memory with some data
    for (int i = MAX_SIZE; i < size; i++) {
        ptr[i] = i;
    }

    // Print the updated memory content
    printf("\nUpdated Memory Content:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", ptr[i]);
    }
    printf("\n");

    // Free the memory
    free(ptr);

    printf("\nCase Closed! You have successfully managed memory like a true detective.\n");

    return 0;
}