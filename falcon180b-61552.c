//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_WORKERS 10
#define MAX_REQUESTS 1000

// Function to be executed by workers
void worker_function(int worker_id, int num_requests, double *results) {
    int i;
    double sum = 0;

    for (i = 0; i < num_requests; i++) {
        sum += pow(i, 2);
    }

    results[worker_id] = sum;
}

int main() {
    int i, num_workers, num_requests;
    pthread_t workers[MAX_WORKERS];
    double results[MAX_WORKERS];
    struct timespec start_time, end_time;

    // Get number of workers and requests from user
    printf("Enter number of workers: ");
    scanf("%d", &num_workers);

    printf("Enter number of requests per worker: ");
    scanf("%d", &num_requests);

    // Create worker threads
    for (i = 0; i < num_workers; i++) {
        pthread_create(&workers[i], NULL, worker_function, (void *)&num_requests);
    }

    // Join worker threads
    for (i = 0; i < num_workers; i++) {
        pthread_join(workers[i], NULL);
    }

    // Calculate total execution time
    clock_gettime(CLOCK_REALTIME, &start_time);
    worker_function(0, num_requests, results);
    clock_gettime(CLOCK_REALTIME, &end_time);

    double total_time = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_nsec - start_time.tv_nsec) / 1000000000.0;

    // Print results
    printf("Results:\n");
    for (i = 0; i < num_workers; i++) {
        printf("Worker %d: %f\n", i, results[i]);
    }

    printf("Total execution time: %f seconds\n", total_time);

    return 0;
}