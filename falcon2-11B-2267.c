//Falcon2-11B DATASET v1.0 Category: Memory management ; Style: interoperable
;
#include <stdio.h>
#include <stdlib.h>

// Function to allocate memory for an array of integers
int* allocate_memory(int size) {
    int* arr = (int*) malloc(size * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return arr;
}

// Function to free memory allocated for an array of integers
void free_memory(int* arr) {
    free(arr);
}

// Function to print an array of integers
void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int size = 5;
    int* arr = allocate_memory(size);

    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    // Assigning values to the array
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;
    arr[3] = 40;
    arr[4] = 50;

    // Printing the array
    print_array(arr, size);

    // Freeing the allocated memory
    free_memory(arr);

    return 0;
}