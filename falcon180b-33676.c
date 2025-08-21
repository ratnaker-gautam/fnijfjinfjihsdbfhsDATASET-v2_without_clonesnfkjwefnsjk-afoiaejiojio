//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000 // Maximum number of integers to generate
#define NUM_RUNS 10 // Number of times to run the benchmark

void generate_random_integers(int *array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

double get_elapsed_time(struct timespec start, struct timespec end) {
    double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000.0;
    return elapsed_time;
}

int main() {
    int array[MAX_SIZE];
    struct timespec start, end;

    // Generate random integers
    generate_random_integers(array, MAX_SIZE);

    // Run the benchmark
    for (int i = 0; i < NUM_RUNS; i++) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        bubble_sort(array, MAX_SIZE);
        clock_gettime(CLOCK_MONOTONIC, &end);

        double elapsed_time = get_elapsed_time(start, end);
        printf("Run %d: Elapsed time: %.6f seconds\n", i + 1, elapsed_time);
    }

    return 0;
}