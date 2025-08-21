//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

int main() {
    int *array = (int *) malloc(ARRAY_SIZE * sizeof(int));

    if (array == NULL) {
        printf("Error: Could not allocate memory.\n");
        exit(1);
    }

    // Fill array with random numbers
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort array using quicksort
    clock_t start_time = clock();
    quicksort(array, 0, ARRAY_SIZE - 1);
    clock_t end_time = clock();

    double elapsed_time = (double) (end_time - start_time) / CLOCKS_PER_SEC;

    printf("Quicksort completed in %.2f seconds.\n", elapsed_time);

    free(array);

    return 0;
}

void quicksort(int *array, int left, int right) {
    int i = left, j = right;
    int pivot = array[(left + right) / 2];

    while (i <= j) {
        while (array[i] > pivot) {
            i++;
        }
        while (array[j] < pivot) {
            j--;
        }
        if (i <= j) {
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j) {
        quicksort(array, left, j);
    }
    if (i < right) {
        quicksort(array, i, right);
    }
}