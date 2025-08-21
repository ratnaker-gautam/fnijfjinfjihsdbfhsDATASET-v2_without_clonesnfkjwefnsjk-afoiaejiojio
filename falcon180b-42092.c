//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to perform linear search on an array
int linearSearch(int arr[], int size, int target) {
    int i;
    for (i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1; // Element not found
}

// Function to perform binary search on a sorted array
int binarySearch(int arr[], int size, int target) {
    int left = 0, right = size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return -1; // Element not found
}

int main() {
    int arr[] = {1, 3, 5, 7, 9, 11};
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = 7;

    // Linear search
    int result1 = linearSearch(arr, size, target);
    if (result1!= -1) {
        printf("Element found at index %d\n", result1);
    }
    else {
        printf("Element not found\n");
    }

    // Binary search
    int result2 = binarySearch(arr, size, target);
    if (result2!= -1) {
        printf("Element found at index %d\n", result2);
    }
    else {
        printf("Element not found\n");
    }

    return 0;
}