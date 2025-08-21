//Falcon-180B DATASET v1.0 Category: Data mining ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_DATA_SIZE 1000

typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} ThreadData;

int data[MAX_DATA_SIZE]; // Sample data to be mined

void *thread_func(void *arg) {
    ThreadData *thread_data = (ThreadData *) arg;
    int thread_id = thread_data->thread_id;
    int start_index = thread_data->start_index;
    int end_index = thread_data->end_index;

    int sum = 0;
    for (int i = start_index; i <= end_index; i++) {
        sum += data[i];
    }

    printf("Thread %d computed sum of data from index %d to %d: %d\n", thread_id, start_index, end_index, sum);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];

    // Initialize data to be mined
    for (int i = 0; i < MAX_DATA_SIZE; i++) {
        data[i] = i;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        ThreadData thread_data;
        thread_data.thread_id = i + 1;
        thread_data.start_index = i * (MAX_DATA_SIZE / NUM_THREADS);
        thread_data.end_index = (i + 1) * (MAX_DATA_SIZE / NUM_THREADS) - 1;
        if (i == NUM_THREADS - 1) {
            thread_data.end_index = MAX_DATA_SIZE - 1;
        }

        pthread_create(&threads[i], NULL, thread_func, &thread_data);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}