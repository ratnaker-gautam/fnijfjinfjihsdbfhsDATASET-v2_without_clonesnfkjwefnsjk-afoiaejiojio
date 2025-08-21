//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int *array;
    int i, j;
    clock_t start, end;

    // Allocate array of size MAX_SIZE
    array = (int*) malloc(MAX_SIZE * sizeof(int));

    // Initialize array with random values
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort array using merge sort
    start = clock();
    merge_sort(array, 0, MAX_SIZE - 1);
    end = clock();

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Free memory
    free(array);

    return 0;
}

// Merge sort function
void merge_sort(int *array, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(array, left, mid);
        merge_sort(array, mid + 1, right);
        merge(array, left, mid, right);
    }
}

// Merge function
void merge(int *array, int left, int mid, int right) {
    int i, j, k;
    int *temp;

    temp = (int*) malloc((right - left + 1) * sizeof(int));

    i = left;
    j = mid + 1;
    k = 0;

    while (i <= mid && j <= right) {
        if (array[i] <= array[j]) {
            temp[k++] = array[i++];
        } else {
            temp[k++] = array[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = array[i++];
    }

    while (j <= right) {
        temp[k++] = array[j++];
    }

    for (i = left; i <= right; i++) {
        array[i] = temp[i - left];
    }

    free(temp);
}