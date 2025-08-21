//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100
#define SWAP_THRESHOLD 10

void swap_elements(int arr[], int left, int right) {
    int temp = arr[left];
    arr[left] = arr[right];
    arr[right] = temp;
}

void quicksort(int arr[], int left, int right) {
    int pivot = partition(arr, left, right);
    if (pivot - left < SWAP_THRESHOLD) {
        // Recursive call for left and right subarrays
        quicksort(arr, left, pivot - 1);
        quicksort(arr, pivot + 1, right);
    } else {
        // Iterative swap for left and right subarrays
        int i = left + 1;
        while (i <= right) {
            if (arr[i] < arr[pivot]) {
                swap_elements(arr, i, pivot);
                i++;
            } else {
                i++;
            }
        }
    }
}

int partition(int arr[], int left, int right) {
    int pivot = arr[right];
    int i = left - 1;
    for (int j = left; j <= right - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap_elements(arr, i, j);
        }
    }
    i++;
    return i;
}

int main() {
    int arr[MAX_ARRAY_SIZE];
    int n = sizeof(arr) / sizeof(arr[0]);
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    quicksort(arr, 0, n - 1);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}