//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

#define NUM_POINTS 1000000  // Total number of random points
#define NUM_THREADS 4       // Total number of threads

typedef struct {
    int points_in_circle;
    int total_points;
} ThreadData;

void *monte_carlo(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int count = 0;

    for (int i = 0; i < data->total_points; i++) {
        double x = (double)rand() / RAND_MAX;
        double y = (double)rand() / RAND_MAX;
        if (sqrt(x * x + y * y) <= 1.0) {
            count++;
        }
    }

    data->points_in_circle = count;
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int total_points_per_thread = NUM_POINTS / NUM_THREADS;
    
    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].points_in_circle = 0;
        thread_data[i].total_points = total_points_per_thread;
        pthread_create(&threads[i], NULL, monte_carlo, (void *)&thread_data[i]);
    }

    // Join threads and sum the number of points in the circle
    int total_points_in_circle = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_points_in_circle += thread_data[i].points_in_circle;
    }

    // Estimate the value of Pi
    double pi_estimate = 4.0 * total_points_in_circle / NUM_POINTS;
    printf("Estimated value of Pi = %f\n", pi_estimate);
    
    return 0;
}