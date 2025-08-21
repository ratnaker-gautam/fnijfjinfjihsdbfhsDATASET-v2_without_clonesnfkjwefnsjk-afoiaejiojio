//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 25000000  // Total iterations per thread

typedef struct {
    long inside_circle;
    long total_iterations;
} ThreadData;

void* calculate_pi(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    data->inside_circle = 0;

    unsigned int seed = time(NULL) ^ pthread_self(); // Unique seed for each thread
    for (long i = 0; i < data->total_iterations; i++) {
        double x = (double)rand_r(&seed) / RAND_MAX; // Random x coordinate
        double y = (double)rand_r(&seed) / RAND_MAX; // Random y coordinate

        // Check if the point is inside the unit circle
        if ((x * x + y * y) <= 1.0) {
            data->inside_circle++;
        }
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long total_inside_circle = 0;

    // Start the clock to measure the execution time
    clock_t start_time = clock();

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].total_iterations = NUM_ITERATIONS;
        pthread_create(&threads[i], NULL, calculate_pi, (void*)&thread_data[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_inside_circle += thread_data[i].inside_circle;
    }

    double pi_estimate = (4.0 * total_inside_circle) / (NUM_THREADS * NUM_ITERATIONS);

    // Stop the clock
    clock_t end_time = clock();
    double cpu_time_used = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    printf("Estimated value of π = %.8f\n", pi_estimate);
    printf("Time taken: %.3f seconds\n", cpu_time_used);

    return 0;
}