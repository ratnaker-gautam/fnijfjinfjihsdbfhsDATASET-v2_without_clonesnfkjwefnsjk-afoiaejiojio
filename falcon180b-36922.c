//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_THREADS 4
#define PI 3.14159265359
#define MAX_ITERATIONS 1000000

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *sum_thread(void *arg) {
    thread_data *data = (thread_data *) arg;
    int id = data->id;
    int start = data->start;
    int end = data->end;
    double sum = 0;

    for (int i = start; i <= end; i++) {
        double x = (double)i / MAX_ITERATIONS;
        sum += 4.0 / (1.0 + x * x);
    }

    printf("Thread %d computed the value of pi as: %f\n", id, sum * PI);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start = i * MAX_ITERATIONS / NUM_THREADS;
        data[i].end = (i + 1) * MAX_ITERATIONS / NUM_THREADS;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}