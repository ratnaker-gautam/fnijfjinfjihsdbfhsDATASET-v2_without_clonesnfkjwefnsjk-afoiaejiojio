//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

// Define the maximum size of the array
#define MAX_SIZE 1000

// Define the structure of the element to be searched
typedef struct {
    int data;
    int key;
} element;

// Define the function to perform binary search
int binarySearch(element arr[], int key, int size) {
    int left = 0;
    int right = size - 1;
    int mid;

    // Continue searching until the key is found or the array is exhausted
    while (left <= right) {
        mid = left + (right - left) / 2;
        if (arr[mid].key == key) {
            return mid;
        } else if (arr[mid].key < key) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    // If the key is not found, return -1
    return -1;
}

// Define the main function to initialize the array, search for the key, and print the result
int main() {
    element arr[MAX_SIZE];
    int size, i, key, result;

    // Initialize the array with random elements
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i].data = rand() % 1000;
        arr[i].key = rand() % 1000;
    }

    // Sort the array by key
    for (i = 0; i < MAX_SIZE - 1; i++) {
        for (int j = i + 1; j < MAX_SIZE; j++) {
            if (arr[i].key > arr[j].key) {
                element temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Get the size of the array and the key to search for
    printf("Enter the size of the array: ");
    scanf("%d", &size);
    printf("Enter the key to search for: ");
    scanf("%d", &key);

    // Perform the binary search and print the result
    result = binarySearch(arr, key, size);
    if (result == -1) {
        printf("The key was not found in the array.\n");
    } else {
        printf("The key was found at index %d.\n", result);
    }

    return 0;
}