//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 10

// Function to calculate the sum of squares of numbers in an array
void sum_of_squares(int arr[], int size) {
    int i;
    int sum = 0;

    for (i = 0; i < size; i++) {
        sum += arr[i] * arr[i];
    }

    printf("Sum of squares: %d\n", sum);
}

// Function to generate an array with random numbers
void generate_array(int arr[], int size) {
    int i;

    for (i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to run the benchmark
void benchmark(int arr[], int size, int num_threads) {
    int i;
    int thread_size = size / num_threads;
    pthread_t threads[MAX_THREADS];
    int rc;

    // Create threads
    for (i = 0; i < num_threads; i++) {
        rc = pthread_create(&threads[i], NULL, (void *)sum_of_squares, (void *)&arr[i * thread_size]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }
}

int main(int argc, char *argv[]) {
    int size = MAX_SIZE;
    int num_threads = MAX_THREADS;
    int arr[MAX_SIZE];
    double time_taken;
    int i;

    // Seed random number generator
    srand(time(NULL));

    // Generate array
    generate_array(arr, size);

    // Run benchmark
    struct timespec start_time, end_time;
    clock_gettime(CLOCK_MONOTONIC, &start_time);
    benchmark(arr, size, num_threads);
    clock_gettime(CLOCK_MONOTONIC, &end_time);
    time_taken = (double)(end_time.tv_sec - start_time.tv_sec) + (double)(end_time.tv_nsec - start_time.tv_nsec) / 1000000000.0;

    // Print results
    printf("Array size: %d\n", size);
    printf("Number of threads: %d\n", num_threads);
    printf("Time taken: %.6f seconds\n", time_taken);

    return 0;
}