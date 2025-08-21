//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8
#define PI 3.14159265358979323846

typedef struct {
    int id;
    int start;
    int end;
    double *data;
} thread_data_t;

void *thread_func(void *arg) {
    int id = *(int *) arg;
    thread_data_t *data = (thread_data_t *) arg;

    for (int i = data->start; i <= data->end; i++) {
        data->data[i] = sin(i * PI / MAX_SIZE);
    }

    return NULL;
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];

    srand(time(NULL));

    double *data = (double *) malloc(MAX_SIZE * sizeof(double));

    for (int i = 0; i < MAX_SIZE; i++) {
        data[i] = rand() % 100;
    }

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].id = i;
        thread_data[i].start = i * MAX_SIZE / num_threads;
        thread_data[i].end = (i + 1) * MAX_SIZE / num_threads;
        thread_data[i].data = data;

        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(data);
    return 0;
}