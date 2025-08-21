//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Data structure to hold the results of the benchmark
typedef struct {
    double time_taken;
    long long int iterations;
} benchmark_result;

// Function to perform the benchmark
void *benchmark(void *args) {
    // Get the number of iterations to perform
    long long int iterations = *(long long int *)args;

    // Start the timer
    clock_t start = clock();

    // Perform the benchmark
    for (long long int i = 0; i < iterations; i++) {
        // Do some work
    }

    // Stop the timer
    clock_t end = clock();

    // Calculate the time taken
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Store the results in the data structure
    benchmark_result *result = (benchmark_result *)malloc(sizeof(benchmark_result));
    result->time_taken = time_taken;
    result->iterations = iterations;

    // Return the results
    return result;
}

// Main function
int main() {
    // Get the number of threads to use
    int num_threads;
    printf("Enter the number of threads to use: ");
    scanf("%d", &num_threads);

    // Get the number of iterations to perform
    long long int iterations;
    printf("Enter the number of iterations to perform: ");
    scanf("%lld", &iterations);

    // Create the threads
    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, benchmark, &iterations);
    }

    // Join the threads
    benchmark_result *results[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], (void **)&results[i]);
    }

    // Calculate the average time taken
    double avg_time_taken = 0;
    for (int i = 0; i < num_threads; i++) {
        avg_time_taken += results[i]->time_taken;
    }
    avg_time_taken /= num_threads;

    // Print the results
    printf("Average time taken: %f seconds\n", avg_time_taken);
    printf("Total iterations performed: %lld\n", iterations * num_threads);

    return 0;
}