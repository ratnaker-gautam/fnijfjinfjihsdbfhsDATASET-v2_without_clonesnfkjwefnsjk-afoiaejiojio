//Falcon-180B DATASET v1.0 Category: Recursive ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Function to perform binary search on a sorted array
int binarySearch(int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == target) {
            return mid;
        }

        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

// Function to recursively search for a target value in a sorted array
int recursiveBinarySearch(int arr[], int size, int target) {
    if (size == 0) {
        return -1;
    }

    int mid = size / 2;
    int result = recursiveBinarySearch(arr, mid, target);

    if (result!= -1) {
        return result;
    }

    if (arr[mid] < target) {
        return recursiveBinarySearch(arr + mid + 1, size - mid - 1, target);
    } else {
        return recursiveBinarySearch(arr, mid - 1, target);
    }
}

int main() {
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15};
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = 7;

    int index = binarySearch(arr, size, target);

    if (index!= -1) {
        printf("Element found at index: %d\n", index);
    } else {
        printf("Element not found in the array\n");
    }

    index = recursiveBinarySearch(arr, size, target);

    if (index!= -1) {
        printf("Element found at index: %d\n", index);
    } else {
        printf("Element not found in the array\n");
    }

    return 0;
}