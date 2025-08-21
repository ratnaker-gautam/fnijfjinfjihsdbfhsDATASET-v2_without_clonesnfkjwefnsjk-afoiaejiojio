//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 4
#define MAX_POINTS 100000

typedef struct {
    int start;
    int end;
    int result; // Number of points inside the circle
} ThreadData;

void* count_points_in_circle(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int count = 0;

    for (int i = data->start; i < data->end; i++) {
        double x = ((double)rand() / RAND_MAX) * 2.0 - 1.0; // Random point in range [-1, 1]
        double y = ((double)rand() / RAND_MAX) * 2.0 - 1.0; // Random point in range [-1, 1]

        if (sqrt(x * x + y * y) <= 1.0) { // Check if inside the circle
            count++;
        }
    }

    data->result = count;
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];
    int points_per_thread = MAX_POINTS / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].start = i * points_per_thread;
        threadData[i].end = (i + 1) * points_per_thread;
        threadData[i].result = 0;

        pthread_create(&threads[i], NULL, count_points_in_circle, (void*)&threadData[i]);
    }

    int total_inside_circle = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_inside_circle += threadData[i].result;
    }

    double pi_estimate = (4.0 * total_inside_circle) / MAX_POINTS;
    printf("Estimated value of PI: %f\n", pi_estimate);

    return 0;
}