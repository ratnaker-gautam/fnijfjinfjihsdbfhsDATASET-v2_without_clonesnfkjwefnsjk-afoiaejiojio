//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Random numbers from 0 to 999
    }
}

void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (i % 10 == 0) printf("\n"); // Newline every 10 elements for readability
        printf("%4d ", arr[i]);
    }
    printf("\n");
}

int linearSearch(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i; // Found the target, return its index
        }
    }
    return -1; // Target not found
}

int binarySearch(int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid; // Found the target, return its index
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
                // Swap arr[j] and arr[j+1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    int arr[SIZE];
    generateRandomArray(arr, SIZE);

    printf("Generated Array:");
    displayArray(arr, SIZE);

    printf("\nSorting the array using Bubble Sort...\n");
    bubbleSort(arr, SIZE);

    printf("Sorted Array:");
    displayArray(arr, SIZE);

    int target;
    printf("\nEnter a number to search for (0-999): ");
    scanf("%d", &target);

    printf("Searching for %d using Linear Search...\n", target);
    int linearResult = linearSearch(arr, SIZE, target);
    if (linearResult != -1) {
        printf("Linear Search: %d found at index %d.\n", target, linearResult);
    } else {
        printf("Linear Search: %d not found.\n", target);
    }

    printf("Searching for %d using Binary Search...\n", target);
    int binaryResult = binarySearch(arr, SIZE, target);
    if (binaryResult != -1) {
        printf("Binary Search: %d found at index %d.\n", target, binaryResult);
    } else {
        printf("Binary Search: %d not found.\n", target);
    }

    return 0;
}