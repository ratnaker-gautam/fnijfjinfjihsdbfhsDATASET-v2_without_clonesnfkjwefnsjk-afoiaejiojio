//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort the array
void sort(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    int j = high;

    // Find the position of the pivot element
    while (i <= j) {
        while (arr[i] < pivot) {
            i++;
        }
        while (arr[j] > pivot) {
            j--;
        }

        // If i and j are at the same position, then no need to swap
        if (i > j) {
            break;
        }

        // Swap the elements
        swap(&arr[i], &arr[j]);
    }

    // If the pivot element is at the first position, then no need to sort
    if (i == low) {
        return;
    }

    // Recursively sort the left and right parts
    sort(arr, low, i - 1);
    sort(arr, i + 1, high);
}

// Main function
int main() {
    int arr[5] = {4, 2, 7, 1, 3};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Print the unsorted array
    printf("Before Sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array
    sort(arr, 0, n - 1);

    // Print the sorted array
    printf("After Sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}