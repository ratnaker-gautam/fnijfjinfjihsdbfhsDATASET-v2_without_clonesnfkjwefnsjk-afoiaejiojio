//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10000

// Function to search for a given element in an array
int binarySearch(int arr[], int size, int element) {
    int left = 0;
    int right = size - 1;
    int mid;

    while (left <= right) {
        mid = left + (right - left) / 2;

        if (arr[mid] == element) {
            return mid;
        } else if (arr[mid] < element) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1; // Element not found
}

int main() {
    int arr[MAX_SIZE];
    int size, element;

    // Fill the array with random integers
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 10000;
    }

    // Get the size of the array
    printf("Enter the size of the array: ");
    scanf("%d", &size);

    // Get the element to search for
    printf("Enter the element to search for: ");
    scanf("%d", &element);

    // Perform binary search on the array
    int result = binarySearch(arr, size, element);

    if (result == -1) {
        printf("%d not found in the array.\n", element);
    } else {
        printf("%d found at position %d.\n", element, result);
    }

    return 0;
}