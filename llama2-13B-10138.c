//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Definition of the comparison function
int compare(int* a, int* b) {
    return (*a - *b);
}

int main() {
    int arr[5] = {3, 1, 2, 5, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Sort the array using quicksort
    quicksort(arr, 0, n - 1);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}

// Definition of the quicksort function
void quicksort(int* arr, int low, int high) {
    int pivot = partition(arr, low, high);
    if (low < pivot) {
        quicksort(arr, low, pivot - 1);
    }
    if (pivot < high) {
        quicksort(arr, pivot + 1, high);
    }
}

// Definition of the partition function
int partition(int* arr, int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    for (int j = low + 1; j <= high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr, i, j);
        }
    }
    swap(arr, low, i - 1);
    return i - 1;
}

// Definition of the swap function
void swap(int* arr, int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}