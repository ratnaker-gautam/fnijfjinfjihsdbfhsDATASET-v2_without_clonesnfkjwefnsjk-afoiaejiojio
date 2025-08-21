//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to search for a string in a given array of strings using linear search
int linear_search(char* arr[], int n, char* target) {
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i], target) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for a string in a given array of strings using binary search
int binary_search(char* arr[], int n, char* target) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (strcmp(arr[mid], target) == 0) {
            return mid;
        } else if (strcmp(arr[mid], target) < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// Function to search for a string in a given array of strings using interpolation search
int interpolation_search(char* arr[], int n, char* target) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int pos = low + (((high - low) / (arr[high] - arr[low])) * (target - arr[low]));
        if (strcmp(arr[pos], target) == 0) {
            return pos;
        } else if (strcmp(arr[pos], target) < 0) {
            low = pos + 1;
        } else {
            high = pos - 1;
        }
    }
    return -1;
}

// Function to search for a string in a given array of strings using exponential search
int exponential_search(char* arr[], int n, char* target) {
    int bound = 1;
    while (bound < n && strcmp(arr[bound], target) < 0) {
        bound *= 2;
    }
    int low = bound / 2;
    int high = bound;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (strcmp(arr[mid], target) == 0) {
            return mid;
        } else if (strcmp(arr[mid], target) < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    char* arr[] = {"apple", "banana", "cherry", "dog", "elephant", "fish", "grape", "house", "ice cream", "juice"};
    int n = sizeof(arr) / sizeof(arr[0]);
    char* target = "grape";

    int linear_search_result = linear_search(arr, n, target);
    int binary_search_result = binary_search(arr, n, target);
    int interpolation_search_result = interpolation_search(arr, n, target);
    int exponential_search_result = exponential_search(arr, n, target);

    printf("Linear Search Result: %d\n", linear_search_result);
    printf("Binary Search Result: %d\n", binary_search_result);
    printf("Interpolation Search Result: %d\n", interpolation_search_result);
    printf("Exponential Search Result: %d\n", exponential_search_result);

    return 0;
}