//Falcon2-11B DATASET v1.0 Category: Memory management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a dynamic array of integers
int* createDynamicArray(int size) {
    int* arr = malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Error: Memory allocation failed.\n");
        return NULL;
    }
    return arr;
}

// Function to free a dynamic array
void freeDynamicArray(int* arr) {
    free(arr);
}

// Function to print an array
void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    int* arr = createDynamicArray(size);
    if (arr == NULL) {
        return 1;
    }

    // Fill the array with values
    for (int i = 0; i < size; i++) {
        arr[i] = i + 1;
    }

    // Print the array
    printf("Array before sorting: \n");
    printArray(arr, size);

    // Sort the array in ascending order using bubble sort
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Print the sorted array
    printf("Array after sorting: \n");
    printArray(arr, size);

    // Free the dynamically allocated memory
    freeDynamicArray(arr);

    return 0;
}