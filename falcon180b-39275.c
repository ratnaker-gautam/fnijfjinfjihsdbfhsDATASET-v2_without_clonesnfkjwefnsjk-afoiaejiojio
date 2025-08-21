//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform linear search on a sorted array
int linearSearch(int arr[], int size, int target) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1; // Target not found
}

// Function to perform binary search on a sorted array
int binarySearch(int arr[], int size, int target) {
    int low = 0;
    int high = size - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1; // Target not found
}

int main() {
    int arr[10] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = 7;

    int result = linearSearch(arr, size, target);
    if (result!= -1) {
        printf("Linear search: Target %d found at index %d\n", target, result);
    } else {
        printf("Linear search: Target %d not found\n", target);
    }

    result = binarySearch(arr, size, target);
    if (result!= -1) {
        printf("Binary search: Target %d found at index %d\n", target, result);
    } else {
        printf("Binary search: Target %d not found\n", target);
    }

    return 0;
}