//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000 // size of array

int main() {
    int *array;
    int i;
    clock_t start, end;
    double cpu_time_used;

    array = (int *)malloc(SIZE * sizeof(int)); // dynamically allocate memory for array

    // initialize array with random numbers
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // sort array using quicksort algorithm
    start = clock();
    quicksort(array, 0, SIZE - 1);
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Time taken: %lf seconds\n", cpu_time_used);

    free(array); // free dynamically allocated memory
    return 0;
}

// quicksort algorithm
void quicksort(int *array, int left, int right) {
    int i = left, j = right;
    int temp;
    int pivot = array[(left + right) / 2];

    // partition
    while (i <= j) {
        while (array[i] > pivot)
            i++;
        while (array[j] < pivot)
            j--;
        if (i <= j) {
            temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
            j--;
        }
    }

    // recursion
    if (left < j)
        quicksort(array, left, j);
    if (i < right)
        quicksort(array, i, right);
}