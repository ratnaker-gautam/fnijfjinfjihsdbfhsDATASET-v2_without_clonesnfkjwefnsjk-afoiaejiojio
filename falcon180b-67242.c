//Falcon-180B DATASET v1.0 Category: Recursive ; Style: expert-level
#include <stdio.h>

// Function to print the elements of an array in reverse order
void printArrayReverse(int arr[], int size) {
    printf("The array in reverse order is: ");
    for (int i = size - 1; i >= 0; i--) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform binary search recursively
int binarySearch(int arr[], int size, int target) {
    int start = 0;
    int end = size - 1;
    int mid;

    // Base case: target not found
    if (start > end) {
        printf("Target not found in the array.\n");
        return -1;
    }

    // Recursive case: binary search
    mid = (start + end) / 2;
    if (arr[mid] == target) {
        return mid;
    } else if (arr[mid] > target) {
        return binarySearch(arr, mid - 1, target);
    } else {
        return binarySearch(arr, mid + 1, target);
    }
}

int main() {
    int arr[] = { 1, 3, 5, 7, 9, 11, 13, 15 };
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = 7;

    // Binary search
    int result = binarySearch(arr, size, target);
    if (result == -1) {
        printf("Target not found in the array.\n");
    } else {
        printf("Target found at index %d.\n", result);
    }

    // Print the array in reverse order
    printArrayReverse(arr, size);

    return 0;
}