//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Custom binary search algorithm
int binary_search(int arr[], int n, int target) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

// Custom ternary search algorithm
int ternary_search(int arr[], int n, int target) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid1 = left + (right - left) / 3;
        int mid2 = right - (right - left) / 3;

        if (arr[mid1] == target) {
            return mid1;
        } else if (arr[mid2] == target) {
            return mid2;
        } else if (arr[mid1] < target) {
            left = mid1 + 1;
        } else if (arr[mid2] > target) {
            right = mid2 - 1;
        } else {
            return -1;
        }
    }

    return -1;
}

// Custom interpolation search algorithm
int interpolation_search(int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int pos = low + (((target - arr[low]) * (high - low)) / (arr[high] - arr[low]));

        if (arr[pos] == target) {
            return pos;
        } else if (arr[pos] < target) {
            low = pos + 1;
        } else {
            high = pos - 1;
        }
    }

    return -1;
}

int main() {
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 13;

    int result = binary_search(arr, n, target);
    if (result == -1) {
        printf("Element not found using binary search.\n");
    } else {
        printf("Element found at index %d using binary search.\n", result);
    }

    result = ternary_search(arr, n, target);
    if (result == -1) {
        printf("Element not found using ternary search.\n");
    } else {
        printf("Element found at index %d using ternary search.\n", result);
    }

    result = interpolation_search(arr, n, target);
    if (result == -1) {
        printf("Element not found using interpolation search.\n");
    } else {
        printf("Element found at index %d using interpolation search.\n", result);
    }

    return 0;
}