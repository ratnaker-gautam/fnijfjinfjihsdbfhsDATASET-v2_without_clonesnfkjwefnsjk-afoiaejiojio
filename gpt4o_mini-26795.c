//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_POINTS 1000000

typedef struct {
    long points_inside_circle;
    long points_total;
} ThreadData;

void *monte_carlo_pi(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    long inside_count = 0;
    
    srand(time(NULL) ^ pthread_self()); // Seed based on thread ID
    for (long i = 0; i < data->points_total; ++i) {
        double x = (double)rand() / RAND_MAX;
        double y = (double)rand() / RAND_MAX;
        
        if (x * x + y * y <= 1.0) {
            ++inside_count;
        }
    }
    
    data->points_inside_circle = inside_count;
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    // Each thread will process this many points
    long points_per_thread = NUM_POINTS / NUM_THREADS;

    // Create threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_data[i].points_total = points_per_thread;
        if (pthread_create(&threads[i], NULL, monte_carlo_pi, &thread_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for threads to finish
    long total_inside_circle = 0;
    for (int i = 0; i < NUM_THREADS; ++i) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("Failed to join thread");
            return 1;
        }
        total_inside_circle += thread_data[i].points_inside_circle;
    }

    // Calculate Pi
    double pi = 4.0 * total_inside_circle / NUM_POINTS;
    printf("Estimated value of Pi: %.10f\n", pi);

    return 0;
}