//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compare two elements for qsort
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

// Function to print an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (i == 0) {
            printf("[ ");
        }
        printf("%d", arr[i]);
        if (i < size - 1) {
            printf(", ");
        } else {
            printf(" ]\n");
        }
    }
}

// Function to sort an array using the quicksort algorithm
void quickSort(int arr[], int size) {
    qsort(arr, size, sizeof(int), compare);
}

// Function to generate random numbers for the array
void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Random numbers between 0 and 999
    }
}

// Function to check if the array is sorted
int isSorted(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        if (arr[i] < arr[i - 1]) {
            return 0; // Array is not sorted
        }
    }
    return 1; // Array is sorted
}

// Function to create a copy of the array
void copyArray(int source[], int destination[], int size) {
    memcpy(destination, source, size * sizeof(int));
}

// Main function
int main() {
    int size = 15; // Size of the array
    int *arr = (int*)malloc(size * sizeof(int)); // Dynamic memory allocation for the array
    if (arr == NULL) {
        perror("Unable to allocate memory for the array");
        return EXIT_FAILURE;
    }

    // Generate random numbers and print the original array
    generateRandomArray(arr, size);
    printf("Original array: ");
    printArray(arr, size);

    // Create a copy of the array for comparison
    int *arrCopy = (int*)malloc(size * sizeof(int));
    if (arrCopy == NULL) {
        perror("Unable to allocate memory for the copy of the array");
        free(arr);
        return EXIT_FAILURE;
    }
    copyArray(arr, arrCopy, size);

    // Sort the array
    quickSort(arr, size);
    printf("Sorted array: ");
    printArray(arr, size);

    // Check if the sorting was successful
    if (isSorted(arr, size)) {
        printf("The array has been sorted successfully!\n");
    } else {
        printf("Sorting failed!\n");
    }

    // Display the comparison with the copied array for validation
    printf("Original array (for comparison): ");
    printArray(arrCopy, size);

    // Free allocated memory
    free(arr);
    free(arrCopy);

    return EXIT_SUCCESS;
}