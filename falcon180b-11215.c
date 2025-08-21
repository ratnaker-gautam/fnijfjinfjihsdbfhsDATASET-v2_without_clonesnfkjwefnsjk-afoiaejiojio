//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

// Function to fill an array with random numbers
void fill_array(int *array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

// Function to sort an array using quicksort
void quicksort(int *array, int left, int right) {
    if (left >= right) {
        return;
    }

    int pivot = array[(left + right) / 2];
    int i = left, j = right;

    while (i <= j) {
        while (array[i] < pivot) {
            i++;
        }
        while (array[j] > pivot) {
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

    quicksort(array, left, j);
    quicksort(array, i, right);
}

// Function to measure the time taken by a function
double measure_time(void (*func)(void)) {
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    func();
    end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    return cpu_time_used;
}

int main() {
    int array[ARRAY_SIZE];

    // Fill the array with random numbers
    fill_array(array, ARRAY_SIZE);

    // Measure the time taken by quicksort
    double time_taken = measure_time(quicksort);

    printf("Time taken by quicksort: %.6f seconds\n", time_taken);

    return 0;
}