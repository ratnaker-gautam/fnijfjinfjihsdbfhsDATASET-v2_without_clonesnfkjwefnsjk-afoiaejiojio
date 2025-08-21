//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[]) {
    int size = 1000000;
    int* arr = (int*) malloc(size * sizeof(int));
    int i;

    // Initialize array with random values
    for (i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using Merge Sort
    clock_t start = clock();
    mergeSort(arr, 0, size - 1);
    clock_t end = clock();

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate and print time taken for sorting
    double timeTaken = (double) (end - start) / CLOCKS_PER_SEC;
    printf("Time taken for sorting: %.6f seconds\n", timeTaken);

    free(arr);
    return 0;
}

void merge(int* arr, int left, int mid, int right) {
    int* temp = (int*) malloc(right - left + 1);
    int i = left, j = mid + 1, k = 0;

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

    free(temp);
}

void mergeSort(int* arr, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}