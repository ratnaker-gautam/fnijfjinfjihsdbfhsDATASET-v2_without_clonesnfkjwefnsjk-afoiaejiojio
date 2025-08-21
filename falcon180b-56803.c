//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

// Define a struct to hold the elements of the array
struct element {
    int data;
    int index;
};

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to partition the array
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr, i, j);
        }
    }

    swap(arr, i + 1, high);
    return i + 1;
}

// Function to perform binary search
int binarySearch(int arr[], int target, int low, int high) {
    if (high >= low) {
        int mid = partition(arr, low, high);

        if (arr[mid] == target)
            return mid;

        if (arr[mid] > target)
            return binarySearch(arr, target, low, mid - 1);

        return binarySearch(arr, target, mid + 1, high);
    }

    return -1;
}

// Function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {3, 1, 4, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 1;

    printf("Original array:\n");
    printArray(arr, n);

    int result = binarySearch(arr, target, 0, n - 1);

    if (result == -1)
        printf("Element not found!\n");
    else
        printf("Element found at index %d.\n", result);

    return 0;
}