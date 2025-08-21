//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_THREADS 100

// Struct to hold data for each thread
typedef struct {
    int start_index;
    int end_index;
    int thread_id;
} ThreadData;

// Function to perform computation on a range of data
void compute(int *data, int start_index, int end_index, int thread_id) {
    int sum = 0;
    for (int i = start_index; i <= end_index; i++) {
        sum += data[i];
    }
    printf("Thread %d computed sum: %d\n", thread_id, sum);
}

// Function to create threads and perform computation
void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int *array = (int *) malloc(MAX_SIZE * sizeof(int));
    for (int i = 0; i < MAX_SIZE; i++) {
        array[i] = i;
    }
    compute(array, data->start_index, data->end_index, data->thread_id);
    free(array);
    return NULL;
}

int main() {
    int num_threads = 4;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    int i, j, start_index, end_index;
    for (i = 0; i < num_threads; i++) {
        start_index = i * (MAX_SIZE / num_threads);
        end_index = (i == num_threads - 1)? MAX_SIZE : start_index + (MAX_SIZE / num_threads);
        data[i].start_index = start_index;
        data[i].end_index = end_index;
        data[i].thread_id = i;
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}