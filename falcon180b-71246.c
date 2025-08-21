//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_ITERATIONS 1000

int main() {
    int i, j, k;
    int *arr1, *arr2;
    clock_t start, end;
    double cpu_time_used;

    arr1 = (int *)malloc(MAX_SIZE * sizeof(int));
    arr2 = (int *)malloc(MAX_SIZE * sizeof(int));

    // Initialize arrays
    for (i = 0; i < MAX_SIZE; i++) {
        arr1[i] = i;
        arr2[i] = MAX_SIZE - i - 1;
    }

    // Merge sort algorithm
    for (k = 1; k <= MAX_SIZE; k *= 2) {
        for (i = 0; i < MAX_SIZE; i += 2*k) {
            j = i + k - 1;
            if (j >= MAX_SIZE)
                j = MAX_SIZE - 1;

            merge(arr1, arr2, i, j);
        }
    }

    // Print sorted array
    printf("Sorted array: ");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\n");

    start = clock();
    for (i = 0; i < NUM_ITERATIONS; i++) {
        merge_sort(arr1, arr2);
    }
    end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Time taken by merge sort algorithm: %lf seconds\n", cpu_time_used);

    free(arr1);
    free(arr2);

    return 0;
}

void merge(int *arr1, int *arr2, int left, int right) {
    int i = left, j = right, k = 0;

    int *temp = (int *)malloc(MAX_SIZE * sizeof(int));

    while (i <= left && j <= right) {
        if (arr1[i] <= arr2[j]) {
            temp[k++] = arr1[i++];
        } else {
            temp[k++] = arr2[j++];
        }
    }

    while (i <= left) {
        temp[k++] = arr1[i++];
    }

    while (j <= right) {
        temp[k++] = arr2[j++];
    }

    for (i = left; i <= right; i++) {
        arr1[i] = temp[i - left];
    }

    free(temp);
}

void merge_sort(int *arr1, int *arr2) {
    merge_sort_helper(arr1, arr2, 0, MAX_SIZE - 1);
}

void merge_sort_helper(int *arr1, int *arr2, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        merge_sort_helper(arr1, arr2, left, mid);
        merge_sort_helper(arr1, arr2, mid + 1, right);

        merge(arr1, arr2, left, right);
    }
}