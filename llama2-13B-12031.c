//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 10000
#define SWAP_THRESHOLD 10

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array using quicksort
void quicksort(int arr[], int low, int high) {
    int i, j, pivot;
    // Partition the array into two parts
    pivot = partition(arr, low, high);
    // Recursively sort the two parts
    if (low < high) {
        quicksort(arr, low, pivot - 1);
        quicksort(arr, pivot + 1, high);
    }
}

// Function to partition the array into two parts
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

int main() {
    int arr[MAX_ARRAY_SIZE];
    int n = sizeof(arr) / sizeof(arr[0]);
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }
    int low = 0;
    int high = n - 1;
    while (low < high) {
        // Choose a pivot randomly
        int pivot = arr[rand() % (high - low) + low];
        // Partition the array into two parts
        int pivotIndex = partition(arr, low, high);
        // Recursively sort the two parts
        quicksort(arr, low, pivotIndex - 1);
        quicksort(arr, pivotIndex + 1, high);
        // Adjust the boundaries
        low = pivotIndex + 1;
        high = n - 1;
    }
    // Print the sorted array
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}