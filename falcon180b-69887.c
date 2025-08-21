//Falcon-180B DATASET v1.0 Category: Data mining ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_DATA_SIZE 100000

typedef struct {
    int thread_id;
    int start_index;
    int end_index;
    int *data;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int sum = 0;
    for (int i = data->start_index; i <= data->end_index; i++) {
        sum += data->data[i];
    }
    printf("Thread %d: Sum of data from index %d to %d is %d\n", data->thread_id, data->start_index, data->end_index, sum);
    return NULL;
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    int data_size = MAX_DATA_SIZE;
    int data[MAX_DATA_SIZE];
    int i, j;

    // Initialize data with random values
    for (i = 0; i < data_size; i++) {
        data[i] = rand() % 100;
    }

    // Create threads
    for (i = 0; i < num_threads; i++) {
        thread_data_t thread_data;
        thread_data.thread_id = i;
        thread_data.data = data;
        thread_data.start_index = i * data_size / num_threads;
        thread_data.end_index = (i + 1) * data_size / num_threads - 1;
        pthread_create(&threads[i], NULL, thread_func, &thread_data);
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}