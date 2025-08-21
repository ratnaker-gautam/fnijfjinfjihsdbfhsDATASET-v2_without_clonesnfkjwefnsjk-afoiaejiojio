//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function declarations
void createArray(int *arr, int size);
void printArray(int *arr, int size);
int linearSearch(int *arr, int size, int target);
int binarySearch(int *arr, int size, int target);
void sortArray(int *arr, int size);

int main() {
    int size = 20;
    int *arr = (int *)malloc(size * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    createArray(arr, size);
    printf("Generated Array:\n");
    printArray(arr, size);

    // Perform linear search
    int targetLinear;
    printf("Enter a number to search using Linear Search: ");
    scanf("%d", &targetLinear);
    int linearIndex = linearSearch(arr, size, targetLinear);
    if (linearIndex != -1) {
        printf("Linear Search: Found %d at index %d\n", targetLinear, linearIndex);
    } else {
        printf("Linear Search: %d not found in the array\n", targetLinear);
    }

    // Sort the array for binary search
    sortArray(arr, size);
    printf("Sorted Array:\n");
    printArray(arr, size);

    // Perform binary search
    int targetBinary;
    printf("Enter a number to search using Binary Search: ");
    scanf("%d", &targetBinary);
    int binaryIndex = binarySearch(arr, size, targetBinary);
    if (binaryIndex != -1) {
        printf("Binary Search: Found %d at index %d\n", targetBinary, binaryIndex);
    } else {
        printf("Binary Search: %d not found in the array\n", targetBinary);
    }

    free(arr);
    return 0;
}

void createArray(int *arr, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

void printArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int linearSearch(int *arr, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i; // Return the index of the found element
        }
    }
    return -1; // Not found
}

void sortArray(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j+1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binarySearch(int *arr, int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid; // Return the index of the found element
        } else if (arr[mid] < target) {
            left = mid + 1; // Move to the right sub-array
        } else {
            right = mid - 1; // Move to the left sub-array
        }
    }
    return -1; // Not found
}