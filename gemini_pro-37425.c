//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom binary search algorithm
int binary_search(const int *arr, int size, int target) {
    int low = 0;
    int high = size - 1;
    int mid;

    while (low <= high) {
        mid = (low + high) / 2;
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

// Custom interpolation search algorithm
int interpolation_search(const int *arr, int size, int target) {
    int low = 0;
    int high = size - 1;
    int mid;

    while (low <= high) {
        mid = low + ((target - arr[low]) * (high - low)) / (arr[high] - arr[low]);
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

// Custom ternary search algorithm
int ternary_search(const int *arr, int size, int target) {
    int left = 0;
    int right = size - 1;
    int mid1, mid2;

    while (left <= right) {
        mid1 = left + (right - left) / 3;
        mid2 = right - (right - left) / 3;
        if (arr[mid1] == target) {
            return mid1;
        } else if (arr[mid2] == target) {
            return mid2;
        } else if (arr[mid1] < target) {
            left = mid1 + 1;
        } else if (arr[mid2] > target) {
            right = mid2 - 1;
        } else {
            return -1; // Target is not present in the array
        }
    }

    return -1; // Target not found
}

int main() {
    // Input array
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Target value to search for
    int target = 13;

    // Perform binary search
    int binary_search_result = binary_search(arr, size, target);
    if (binary_search_result != -1) {
        printf("Target found at index %d using binary search.\n", binary_search_result);
    } else {
        printf("Target not found using binary search.\n");
    }

    // Perform interpolation search
    int interpolation_search_result = interpolation_search(arr, size, target);
    if (interpolation_search_result != -1) {
        printf("Target found at index %d using interpolation search.\n", interpolation_search_result);
    } else {
        printf("Target not found using interpolation search.\n");
    }

    // Perform ternary search
    int ternary_search_result = ternary_search(arr, size, target);
    if (ternary_search_result != -1) {
        printf("Target found at index %d using ternary search.\n", ternary_search_result);
    } else {
        printf("Target not found using ternary search.\n");
    }

    return 0;
}