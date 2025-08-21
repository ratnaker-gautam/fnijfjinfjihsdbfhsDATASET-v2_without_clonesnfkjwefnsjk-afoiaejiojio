//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to check if given element is present in the array
int search(int arr[], int size, int element) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == element) {
            return i;
        }
    }
    return -1;
}

// Function to perform linear search
int linearSearch(int arr[], int size, int element) {
    int index = 0;
    while (index < size) {
        if (arr[index] == element) {
            return index;
        }
        index++;
    }
    return -1;
}

// Function to perform binary search
int binarySearch(int arr[], int size, int element) {
    int left = 0;
    int right = size - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (arr[mid] == element) {
            return mid;
        } else if (arr[mid] < element) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

// Function to perform jump search
int jumpSearch(int arr[], int size, int element) {
    int step = sqrt(size);
    int prev = 0;
    while (arr[prev] < element) {
        prev += step;
        if (prev >= size) {
            return -1;
        }
    }
    while (arr[prev] <= element) {
        if (arr[prev] == element) {
            return prev;
        }
        prev++;
        if (prev >= size) {
            return -1;
        }
    }
    return -1;
}

// Function to perform interpolation search
int interpolationSearch(int arr[], int size, int element) {
    int left = 0;
    int right = size - 1;
    while (left <= right && element >= arr[left] && element <= arr[right]) {
        if (left == right) {
            if (arr[left] == element) {
                return left;
            } else {
                return -1;
            }
        }
        int pos = left + ((double)(right - left) / (arr[right] - arr[left])) * (element - arr[left]);
        if (arr[pos] == element) {
            return pos;
        } else if (arr[pos] < element) {
            left = pos + 1;
        } else {
            right = pos - 1;
        }
    }
    return -1;
}

int main() {
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int size = sizeof(arr) / sizeof(arr[0]);
    int element = 7;
    int result = search(arr, size, element);
    if (result == -1) {
        printf("Element not found in the array.\n");
    } else {
        printf("Element found at index %d.\n", result);
    }
    return 0;
}