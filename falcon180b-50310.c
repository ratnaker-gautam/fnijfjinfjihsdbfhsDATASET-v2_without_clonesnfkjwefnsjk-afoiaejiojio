//Falcon-180B DATASET v1.0 Category: Sorting ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

int main() {
    int i, n;
    int *arr;
    double start_time, end_time;

    // Generate an array of integers
    srand(time(NULL));
    arr = (int *)malloc(ARRAY_SIZE * sizeof(int));
    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    // Print the original array
    printf("Original array:\n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array using merge sort
    start_time = clock();
    merge_sort(arr, 0, ARRAY_SIZE - 1);
    end_time = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Print the time taken to sort the array
    printf("Time taken: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    // Free the memory allocated for the array
    free(arr);

    return 0;
}

// Merge sort function
void merge_sort(int arr[], int left, int right) {
    int mid, i, j, k;

    if (left < right) {
        mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Merge function
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1, n2;
    int temp[ARRAY_SIZE];

    n1 = mid - left + 1;
    n2 = right - mid;

    for (i = 0; i < n1; i++) {
        temp[i] = arr[left + i];
    }

    for (i = 0; i < n2; i++) {
        temp[i + n1] = arr[mid + 1 + i];
    }

    i = 0;
    j = n1 - 1;
    k = left;

    while (i < n1 && j < ARRAY_SIZE - 1) {
        if (temp[i] <= temp[j]) {
            arr[k] = temp[i];
            i++;
        } else {
            arr[k] = temp[j];
            j--;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = temp[i];
        i++;
        k++;
    }
}