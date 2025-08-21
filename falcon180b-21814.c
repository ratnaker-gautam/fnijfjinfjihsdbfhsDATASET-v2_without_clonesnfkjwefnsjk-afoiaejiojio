//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int shared_array[ARRAY_SIZE];
pthread_mutex_t mutex;

void init_array() {
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        shared_array[i] = i;
    }
}

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int start_index = thread_id * ARRAY_SIZE / NUM_THREADS;
    int end_index = (thread_id + 1) * ARRAY_SIZE / NUM_THREADS;

    double sum = 0;

    pthread_mutex_lock(&mutex);
    for (int i = start_index; i < end_index; i++) {
        sum += shared_array[i];
    }
    pthread_mutex_unlock(&mutex);

    printf("Thread %d computed sum: %lf\n", thread_id, sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    int i;

    init_array();

    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}