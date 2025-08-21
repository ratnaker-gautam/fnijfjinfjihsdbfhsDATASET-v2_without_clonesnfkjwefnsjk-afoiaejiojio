//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// This function takes an array of integers and its size, and returns the index of the first occurrence of the given target value.
// If the target value is not found, the function returns -1.
int linear_search(int* arr, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

// This function takes an array of integers and its size, and returns the index of the last occurrence of the given target value.
// If the target value is not found, the function returns -1.
int linear_search_last(int* arr, int size, int target) {
    int last_index = -1;
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            last_index = i;
        }
    }
    return last_index;
}

// This function takes an array of integers and its size, and returns the index of the first occurrence of the given target value.
// If the target value is not found, the function returns -1.
int binary_search(int* arr, int size, int target) {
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
    return -1;
}

// This function takes an array of integers and its size, and returns the index of the last occurrence of the given target value.
// If the target value is not found, the function returns -1.
int binary_search_last(int* arr, int size, int target) {
    int low = 0;
    int high = size - 1;
    int mid;

    while (low <= high) {
        mid = (low + high) / 2;
        if (arr[mid] == target) {
            while (arr[mid + 1] == target) {
                mid++;
            }
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// This function takes an array of integers and its size, and returns the index of the first occurrence of the given target value.
// If the target value is not found, the function returns -1.
int interpolation_search(int* arr, int size, int target) {
    int low = 0;
    int high = size - 1;
    int mid;

    while (low <= high) {
        mid = low + (((double)(target - arr[low]) / (arr[high] - arr[low])) * (high - low));
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// This function takes an array of integers and its size, and returns the index of the last occurrence of the given target value.
// If the target value is not found, the function returns -1.
int interpolation_search_last(int* arr, int size, int target) {
    int low = 0;
    int high = size - 1;
    int mid;

    while (low <= high) {
        mid = low + (((double)(target - arr[low]) / (arr[high] - arr[low])) * (high - low));
        if (arr[mid] == target) {
            while (arr[mid + 1] == target) {
                mid++;
            }
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = 15;

    // Find the index of the first occurrence of the target value using linear search.
    int index = linear_search(arr, size, target);
    if (index != -1) {
        printf("The first occurrence of the target value %d is at index %d.\n", target, index);
    } else {
        printf("The target value %d is not found in the array.\n", target);
    }

    // Find the index of the last occurrence of the target value using linear search.
    index = linear_search_last(arr, size, target);
    if (index != -1) {
        printf("The last occurrence of the target value %d is at index %d.\n", target, index);
    } else {
        printf("The target value %d is not found in the array.\n", target);
    }

    // Find the index of the first occurrence of the target value using binary search.
    index = binary_search(arr, size, target);
    if (index != -1) {
        printf("The first occurrence of the target value %d is at index %d.\n", target, index);
    } else {
        printf("The target value %d is not found in the array.\n", target);
    }

    // Find the index of the last occurrence of the target value using binary search.
    index = binary_search_last(arr, size, target);
    if (index != -1) {
        printf("The last occurrence of the target value %d is at index %d.\n", target, index);
    } else {
        printf("The target value %d is not found in the array.\n", target);
    }

    // Find the index of the first occurrence of the target value using interpolation search.
    index = interpolation_search(arr, size, target);
    if (index != -1) {
        printf("The first occurrence of the target value %d is at index %d.\n", target, index);
    } else {
        printf("The target value %d is not found in the array.\n", target);
    }

    // Find the index of the last occurrence of the target value using interpolation search.
    index = interpolation_search_last(arr, size, target);
    if (index != -1) {
        printf("The last occurrence of the target value %d is at index %d.\n", target, index);
    } else {
        printf("The target value %d is not found in the array.\n", target);
    }

    return 0;
}