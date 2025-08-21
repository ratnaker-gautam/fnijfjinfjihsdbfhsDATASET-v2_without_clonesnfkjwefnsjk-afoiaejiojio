//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 1000000
#define ITERATIONS 1000000

int main() {
    int array[MAX_ARRAY_SIZE];
    int i, j, sum = 0;
    clock_t start, end;

    // Fill the array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort
    for (i = 0; i < MAX_ARRAY_SIZE - 1; i++) {
        int pivot = array[i];
        int left = i;
        int right = MAX_ARRAY_SIZE - 1;

        while (left <= right) {
            while (array[left] > pivot) {
                left++;
            }
            while (array[right] < pivot) {
                right--;
            }
            if (left <= right) {
                int temp = array[left];
                array[left] = array[right];
                array[right] = temp;
                left++;
                right--;
            }
        }
    }

    // Calculate the sum of the sorted array
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        sum += array[i];
    }

    // Measure the execution time
    start = clock();
    for (j = 0; j < ITERATIONS; j++) {
        for (i = 0; i < MAX_ARRAY_SIZE; i++) {
            sum += array[i];
        }
    }
    end = clock();

    // Print the results
    printf("Sum of the sorted array: %d\n", sum);
    printf("Execution time: %lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}