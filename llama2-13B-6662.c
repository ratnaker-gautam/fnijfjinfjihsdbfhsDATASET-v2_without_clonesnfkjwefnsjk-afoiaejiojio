//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to swap two integers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array of integers
void sort(int arr[], int low, int high) {
    int mid = (low + high) / 2;
    if (low > high) {
        return; // No need to sort, array is already sorted
    }
    // Divide and conquer sorting algorithm
    sort(arr, low, mid);
    sort(arr, mid + 1, high);
    merge(arr, low, mid, high);
}

// Function to merge two already sorted arrays
void merge(int arr[], int low, int mid, int high) {
    int left = low;
    int right = mid + 1;
    int result = low;
    while (left <= mid && right <= high) {
        if (arr[left] <= arr[right]) {
            arr[result] = arr[left];
            left++;
        } else {
            arr[result] = arr[right];
            right++;
        }
        result++;
    }
    while (left <= mid) {
        arr[result] = arr[left];
        left++;
        result++;
    }
    while (right <= high) {
        arr[result] = arr[right];
        right++;
        result++;
    }
}

int main() {
    int arr[5] = {3, 1, 2, 6, 4};
    int n = sizeof(arr) / sizeof(arr[0]);
    sort(arr, 0, n - 1);
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}