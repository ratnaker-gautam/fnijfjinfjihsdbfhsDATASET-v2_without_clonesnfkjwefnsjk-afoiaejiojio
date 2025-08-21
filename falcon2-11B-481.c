//Falcon2-11B DATASET v1.0 Category: Data structures visualization ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure definition
typedef struct {
    int size;
    int *array;
} Array;

// Function to create an array
Array* createArray(int size) {
    Array* arr = (Array*) malloc(sizeof(Array));
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    arr->size = size;
    arr->array = (int*) malloc(arr->size * sizeof(int));
    if (arr->array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(arr);
        exit(EXIT_FAILURE);
    }
    return arr;
}

// Function to print the array
void printArray(Array* arr) {
    if (arr == NULL) {
        fprintf(stderr, "Invalid array\n");
        return;
    }
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

// Function to free the array
void freeArray(Array* arr) {
    if (arr == NULL) {
        fprintf(stderr, "Invalid array\n");
        return;
    }
    free(arr->array);
    free(arr);
}

// Main function
int main() {
    int size = 5;
    Array* arr = createArray(size);
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }
    for (int i = 0; i < size; i++) {
        arr->array[i] = i;
    }
    printf("Original Array: ");
    printArray(arr);
    printf("\n");

    // Sorting the array using bubble sort
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                int temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
    printf("Sorted Array: ");
    printArray(arr);
    printf("\n");

    freeArray(arr);
    return 0;
}