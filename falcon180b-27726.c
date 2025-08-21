//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define SEARCH_KEY 'X'

// Function to perform a binary search on the array
int binarySearch(int arr[], int size, char key) {
    int left = 0, right = size - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == key) {
            return mid;
        }

        if (arr[mid] < key) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

int main() {
    int arr[MAX_SIZE];
    int size, i;

    // Initialize the array with random values
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 26 + 'A';
    }

    // Print the original array
    printf("Original array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%c ", arr[i]);
    }
    printf("\n");

    // Sort the array in ascending order
    for (i = 0; i < MAX_SIZE - 1; i++) {
        for (int j = i + 1; j < MAX_SIZE; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%c ", arr[i]);
    }
    printf("\n");

    // Search for the key in the sorted array
    int index = binarySearch(arr, MAX_SIZE, SEARCH_KEY);

    // Print the result
    if (index == -1) {
        printf("Key not found!\n");
    } else {
        printf("Key found at index %d!\n", index);
    }

    return 0;
}