//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Custom binary search algorithm
int binary_search(int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;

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

// Custom linear search algorithm
int linear_search(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i;
        }
    }

    return -1; // Target not found
}

// Custom interpolation search algorithm
int interpolation_search(int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int pos = low + (((double)(target - arr[low]) / (arr[high] - arr[low])) * (high - low));

        if (arr[pos] == target) {
            return pos;
        } else if (arr[pos] < target) {
            low = pos + 1;
        } else {
            high = pos - 1;
        }
    }

    return -1; // Target not found
}

// Custom ternary search algorithm
int ternary_search(int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid1 = low + (high - low) / 3;
        int mid2 = high - (high - low) / 3;

        if (arr[mid1] == target) {
            return mid1;
        } else if (arr[mid2] == target) {
            return mid2;
        } else if (arr[mid1] < target) {
            low = mid1 + 1;
        } else if (arr[mid2] > target) {
            high = mid2 - 1;
        } else {
            return -1; // Target not found
        }
    }

    return -1; // Target not found
}

int main() {
    // Initialize an array of numbers
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Target value to search for
    int target = 13;

    // Perform binary search
    int binary_result = binary_search(arr, n, target);
    if (binary_result != -1) {
        printf("Binary search found target at index %d\n", binary_result);
    } else {
        printf("Binary search did not find target\n");
    }

    // Perform linear search
    int linear_result = linear_search(arr, n, target);
    if (linear_result != -1) {
        printf("Linear search found target at index %d\n", linear_result);
    } else {
        printf("Linear search did not find target\n");
    }

    // Perform interpolation search
    int interpolation_result = interpolation_search(arr, n, target);
    if (interpolation_result != -1) {
        printf("Interpolation search found target at index %d\n", interpolation_result);
    } else {
        printf("Interpolation search did not find target\n");
    }

    // Perform ternary search
    int ternary_result = ternary_search(arr, n, target);
    if (ternary_result != -1) {
        printf("Ternary search found target at index %d\n", ternary_result);
    } else {
        printf("Ternary search did not find target\n");
    }

    return 0;
}