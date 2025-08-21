//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 17

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sort(int arr[], int low, int high) {
    int mid = (low + high) / 2;
    if (low >= high) return;
    sort(arr, low, mid);
    sort(arr, mid + 1, high);
    merge(arr, low, mid, high);
}

void merge(int arr[], int low, int mid, int high) {
    int left[mid - low + 1], right[high - mid];
    int i, j, k;

    // Merge left and right halves
    for (i = low; i <= mid; i++) {
        left[i - low] = arr[i];
    }
    for (j = mid + 1; j <= high; j++) {
        right[j - mid] = arr[j];
    }
    k = 0;
    while (k < mid && j < high) {
        if (left[k] <= right[j]) {
            arr[k + j - low] = left[k];
        } else {
            arr[k + j - low] = right[j];
        }
        k++;
        j++;
    }
    while (k < mid) {
        arr[k + j - low] = left[k];
        k++;
    }
    while (j < high) {
        arr[k + j - low] = right[j];
        j++;
    }
}

int main() {
    int arr[MAGIC_NUMBER] = {23, 11, 4, 1, 22, 9, 8, 3};
    int low = 0;
    int high = sizeof(arr) / sizeof(arr[0]) - 1;

    // Use a randomized pivot selection to ensure better
    // distribution of elements in the left and right halves
    int pivot = (low + high) / 2;
    int random = (int)time(NULL) % MAGIC_NUMBER;
    if (random < pivot) pivot++;

    // Sort the left and right halves recursively
    sort(arr, low, pivot);
    sort(arr, pivot + 1, high);

    // Merge the left and right halves
    merge(arr, low, pivot, high);

    // Print the sorted array
    for (int i = low; i <= high; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}