//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int i, j, n;
    int *arr;
    clock_t start, end;

    // Allocate memory for array
    arr = (int *)malloc(MAX_SIZE * sizeof(int));

    // Get array size from user
    printf("Enter array size (<= %d): ", MAX_SIZE);
    scanf("%d", &n);

    // Initialize array with random numbers
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    // Sort array using quicksort algorithm
    start = clock();
    quicksort(arr, 0, n - 1);
    end = clock();

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate and print execution time
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Execution time: %.4f seconds\n", elapsed);

    // Free memory allocated for array
    free(arr);

    return 0;
}

void quicksort(int *arr, int left, int right) {
    int i = left, j = right;
    int pivot = arr[(left + right) / 2];

    while (i <= j) {
        while (arr[i] > pivot) {
            i++;
        }
        while (arr[j] < pivot) {
            j--;
        }
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j) {
        quicksort(arr, left, j);
    }
    if (i < right) {
        quicksort(arr, i, right);
    }
}