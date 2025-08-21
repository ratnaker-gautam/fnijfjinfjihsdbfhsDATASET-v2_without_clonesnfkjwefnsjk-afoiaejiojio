//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_ITERATIONS 1000000

// Function to calculate the sum of all elements in an array
double calculate_sum(int arr[], int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += (double)arr[i];
    }
    return sum;
}

// Function to fill an array with random numbers
void fill_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to benchmark the performance of the calculate_sum function
void benchmark() {
    int arr[MAX_SIZE];
    fill_array(arr, MAX_SIZE);

    int iterations = 0;
    double start_time = 0.0;
    double end_time = 0.0;

    while (iterations < MAX_ITERATIONS) {
        start_time = clock();
        for (int i = 0; i < MAX_SIZE; i++) {
            calculate_sum(arr, MAX_SIZE);
        }
        end_time = clock();

        iterations++;
    }

    double total_time = (end_time - start_time) / CLOCKS_PER_SEC;
    double average_time = total_time / MAX_ITERATIONS;

    printf("Benchmark results:\n");
    printf("Iterations: %d\n", iterations);
    printf("Total time: %.6f seconds\n", total_time);
    printf("Average time: %.6f seconds\n", average_time);
}

int main() {
    benchmark();
    return 0;
}