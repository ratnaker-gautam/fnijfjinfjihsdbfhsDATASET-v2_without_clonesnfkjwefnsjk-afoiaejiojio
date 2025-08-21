//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100
#define SWAP(a, b) { int temp = a; a = b; b = temp; }

void sort_array(int arr[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        sort_array(arr, low, mid);
        sort_array(arr, mid + 1, high);
        merge_arrays(arr, low, mid, high);
    }
}

void merge_arrays(int arr[], int low, int mid, int high) {
    int left[mid - low + 1], right[high - mid];
    int i, j, k;

    // Initialize left and right arrays
    for (i = low; i <= mid; i++) {
        left[i - low] = arr[i];
    }
    for (j = mid + 1; j <= high; j++) {
        right[j - mid] = arr[j];
    }

    // Merge left and right arrays
    i = 0;
    j = 0;
    k = low;
    while (i < mid && j < high) {
        if (left[i] <= right[j]) {
            arr[k] = left[i];
            i++;
        } else {
            arr[k] = right[j];
            j++;
        }
        k++;
    }
    while (i < mid) {
        arr[k] = left[i];
        i++;
        k++;
    }
    while (j < high) {
        arr[k] = right[j];
        j++;
        k++;
    }
}

int main() {
    int arr[MAX_ARRAY_SIZE] = { 4, 2, 7, 1, 3, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    sort_array(arr, 0, n - 1);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}