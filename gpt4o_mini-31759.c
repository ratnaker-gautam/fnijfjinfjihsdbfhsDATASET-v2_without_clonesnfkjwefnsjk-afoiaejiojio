//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define ARRAY_SIZE 10

void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

void printArray(int arr[], int size) {
    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int linearSearch(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i; // Returning index where the target is found
        }
    }
    return -1; // Target not found
}

int binarySearch(int arr[], int size, int target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            return mid; // Target found
        }
        if (arr[mid] < target) {
            left = mid + 1; // Search in the right half
        } else {
            right = mid - 1; // Search in the left half
        }
    }
    return -1; // Target not found
}

void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0)); // Seed for random number generation

    int arr[ARRAY_SIZE];
    generateRandomArray(arr, ARRAY_SIZE);
    printArray(arr, ARRAY_SIZE);

    // Search for a random target
    int target = rand() % 100; // Random target
    printf("Looking for: %d\n", target);

    // Performing linear search
    int linResult = linearSearch(arr, ARRAY_SIZE, target);
    if (linResult != -1) {
        printf("Linear Search: Found at index %d\n", linResult);
    } else {
        printf("Linear Search: Not found\n");
    }

    // Sorting the array for binary search
    bubbleSort(arr, ARRAY_SIZE);
    printf("Sorted Array: ");
    printArray(arr, ARRAY_SIZE);

    // Performing binary search
    int binResult = binarySearch(arr, ARRAY_SIZE, target);
    if (binResult != -1) {
        printf("Binary Search: Found at index %d\n", binResult);
    } else {
        printf("Binary Search: Not found\n");
    }

    // Searching for an existing element
    int existingElement = arr[rand() % ARRAY_SIZE];
    printf("Searching for an existing element: %d\n", existingElement);
    int existingResult = binarySearch(arr, ARRAY_SIZE, existingElement);
    if (existingResult != -1) {
        printf("Binary Search: Found existing element at index %d\n", existingResult);
    } else {
        printf("Binary Search: Existing element not found\n");
    }

    return 0;
}