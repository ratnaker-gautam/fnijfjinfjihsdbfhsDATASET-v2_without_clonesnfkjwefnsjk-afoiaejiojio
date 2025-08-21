//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SWAP(a, b) { int temp = a; a = b; b = temp; }

void sort(int arr[], int low, int high) {
    int mid = (low + high) / 2;
    if (low < high) {
        sort(arr, low, mid);
        sort(arr, mid + 1, high);
        merge(arr, low, mid, high);
    }
}

void merge(int arr[], int low, int mid, int high) {
    int left[mid - low + 1], right[high - mid];
    int i, j, k;

    // Merge the left and right halves
    for (i = low, j = 0; i <= mid; i++, j++) {
        if (i == mid) {
            left[j] = arr[i];
        } else {
            left[j] = arr[i];
            right[j] = arr[i + 1];
        }
    }

    // Merge the left and right halves into the final array
    for (k = low; k <= high; k++) {
        if (left[k] <= right[k]) {
            arr[k] = left[k];
        } else {
            arr[k] = right[k];
        }
    }
}

int main() {
    int arr[10] = { 4, 2, 7, 1, 3, 6, 5, 8, 9 };
    int low = 0, high = sizeof(arr) / sizeof(arr[0]) - 1;

    // Initialize the random seed for reproducible results
    srand(time(NULL));

    // Sort the array 10 times with different random permutations
    for (int i = 0; i < 10; i++) {
        sort(arr, low, high);
    }

    // Print the sorted array
    for (int i = low; i <= high; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}