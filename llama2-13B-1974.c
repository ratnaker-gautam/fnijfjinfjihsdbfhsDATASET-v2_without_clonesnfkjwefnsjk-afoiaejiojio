//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array of integers
void sort(int arr[], int low, int high) {
    if (low < high) {
        // Divide the array into two halves
        int mid = (low + high) / 2;
        sort(arr, low, mid);
        sort(arr, mid + 1, high);

        // Combine the two halves and repeat
        combine(arr, low, mid, high);
    }
}

// Function to combine two sorted halves
void combine(int arr[], int low, int mid, int high) {
    int i, j, k;

    // Merge the two halves
    for (i = low, j = mid + 1; i < high && j < high;) {
        if (*(arr + i) <= *(arr + j)) {
            arr[k] = *(arr + i);
            i++;
        } else {
            arr[k] = *(arr + j);
            j++;
        }
        k++;
    }

    // Copy remaining elements
    for (; i < high; i++) {
        arr[k] = *(arr + i);
        k++;
    }
}

int main() {
    int arr[5] = { 4, 2, 7, 1, 3 };
    int low = 0;
    int high = sizeof(arr) / sizeof(arr[0]) - 1;

    // Sort the array
    sort(arr, low, high);

    // Print the sorted array
    for (int i = low; i <= high; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}