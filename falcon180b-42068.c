//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int main(int argc, char *argv[]) {
    int *array = (int *)malloc(SIZE * sizeof(int));
    int i;

    // Initialize array with random numbers
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 10;
    }

    // Sort the array using merge sort
    clock_t start = clock();
    mergeSort(array, 0, SIZE - 1);
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Time taken to sort the array: %lf seconds\n", time_taken);

    return 0;
}

// Merge sort function
void mergeSort(int *array, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(array, left, mid);
        mergeSort(array, mid + 1, right);
        merge(array, left, mid, right);
    }
}

// Merge function
void merge(int *array, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *left_half = (int *)malloc(n1 * sizeof(int));
    int *right_half = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) {
        left_half[i] = array[left + i];
    }
    for (int j = 0; j < n2; j++) {
        right_half[j] = array[mid + 1 + j];
    }

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (left_half[i] <= right_half[j]) {
            array[k] = left_half[i];
            i++;
        } else {
            array[k] = right_half[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        array[k] = left_half[i];
        i++;
        k++;
    }

    while (j < n2) {
        array[k] = right_half[j];
        j++;
        k++;
    }

    free(left_half);
    free(right_half);
}