//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

// A simple comparator function that takes two integers as input and returns 1 if the first is greater than the second, -1 if the first is less than the second, and 0 if they are equal
int compare(int a, int b) {
    if (a > b) return 1;
    if (a < b) return -1;
    return 0;
}

// A function to swap two elements in an array
void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// The main sorting function
void sort(int arr[], int left, int right) {
    int pivot = partition(arr, left, right);
    if (left < pivot - 1) sort(arr, left, pivot - 1);
    if (pivot + 1 < right) sort(arr, pivot + 1, right);
}

// The partition function, which divides the array into two parts: elements less than the pivot and elements greater than the pivot
int partition(int arr[], int left, int right) {
    int pivot = arr[right];
    int i = left - 1;
    for (int j = left; j <= right; j++) {
        if (compare(arr[j], pivot) < 0) {
            i++;
            swap(arr, i, j);
        }
    }
    swap(arr, i + 1, right);
    return i + 1;
}

int main() {
    int arr[MAX_ARRAY_SIZE] = {5, 2, 8, 3, 1, 6, 4};
    int n = sizeof(arr) / sizeof(arr[0]);
    clock_t start, end;
    double time_taken;

    // Display the original array
    printf("Original array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using the quicksort algorithm
    start = clock();
    sort(arr, 0, n - 1);
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Sorting time: %f seconds\n", time_taken);

    // Display the sorted array
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}