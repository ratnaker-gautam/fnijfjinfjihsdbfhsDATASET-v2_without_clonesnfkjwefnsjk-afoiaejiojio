//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

typedef struct {
    int *elements;
    size_t size;
} DynamicArray;

DynamicArray* createArray(size_t initialSize) {
    if (initialSize > MAX_ARRAY_SIZE) {
        fprintf(stderr, "Error: Initial size exceeds maximum limit of %d\n", MAX_ARRAY_SIZE);
        return NULL;
    }
    
    DynamicArray *array = (DynamicArray *)malloc(sizeof(DynamicArray));
    if (array == NULL) {
        perror("Failed to allocate memory for DynamicArray");
        return NULL;
    }

    array->elements = (int *)malloc(initialSize * sizeof(int));
    if (array->elements == NULL) {
        perror("Failed to allocate memory for array elements");
        free(array);
        return NULL;
    }

    array->size = initialSize;
    return array;
}

void freeArray(DynamicArray *array) {
    if (array != NULL) {
        free(array->elements);
        free(array);
    }
}

void fillArray(DynamicArray *array) {
    if (array == NULL) {
        fprintf(stderr, "Error: Attempt to fill a null DynamicArray\n");
        return;
    }

    for (size_t i = 0; i < array->size; i++) {
        array->elements[i] = rand() % 100;  // Random numbers between 0-99
    }
}

void printArray(const DynamicArray *array) {
    if (array == NULL) {
        fprintf(stderr, "Error: Attempt to print a null DynamicArray\n");
        return;
    }

    printf("DynamicArray contents: ");
    for (size_t i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]);
    }
    printf("\n");
}

DynamicArray* resizeArray(DynamicArray *array, size_t newSize) {
    if (array == NULL) {
        fprintf(stderr, "Error: Attempt to resize a null DynamicArray\n");
        return NULL;
    }
    
    if (newSize > MAX_ARRAY_SIZE) {
        fprintf(stderr, "Error: New size exceeds maximum limit of %d\n", MAX_ARRAY_SIZE);
        return NULL;
    }

    int *newElements = (int *)realloc(array->elements, newSize * sizeof(int));
    if (newElements == NULL) {
        perror("Failed to resize the array");
        return NULL;
    }

    array->elements = newElements;
    array->size = newSize;
    return array;
}

int main() {
    printf("Dynamic Array Error Handling Example\n");

    size_t initialSize = 10;
    DynamicArray *myArray = createArray(initialSize);
    if (myArray == NULL) {
        fprintf(stderr, "Exiting due to memory allocation failure.\n");
        return EXIT_FAILURE;
    }

    fillArray(myArray);
    printArray(myArray);

    size_t newSize = 20;
    if (resizeArray(myArray, newSize) == NULL) {
        fprintf(stderr, "Failed to resize the array. Continuing with the original size.\n");
    }

    fillArray(myArray);
    printArray(myArray);

    freeArray(myArray);

    return EXIT_SUCCESS;
}