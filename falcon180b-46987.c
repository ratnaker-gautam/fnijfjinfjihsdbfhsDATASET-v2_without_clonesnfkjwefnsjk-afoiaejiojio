//Falcon-180B DATASET v1.0 Category: Sorting ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int arr[MAX_SIZE];
    int n, i;

    // Generate random array
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Print unsorted array
    printf("Unsorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort using merge sort
    mergeSort(arr, 0, MAX_SIZE - 1);

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Merge sort function
void mergeSort(int arr[], int left, int right) {
    int mid, i, j, k;
    int temp[MAX_SIZE];

    if (left < right) {
        mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Merge function
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1, n2;
    int temp[MAX_SIZE];

    n1 = mid - left + 1;
    n2 = right - mid;

    i = left;
    j = mid + 1;
    k = left;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (i = left; i <= right; i++) {
        arr[i] = temp[i - left];
    }
}