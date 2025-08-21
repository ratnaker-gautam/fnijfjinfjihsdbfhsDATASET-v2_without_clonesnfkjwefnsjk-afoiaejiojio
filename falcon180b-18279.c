//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 4
#define DATA_SIZE 1000000

int data[DATA_SIZE];
int results[NUM_THREADS];

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int start_index = thread_id * DATA_SIZE / NUM_THREADS;
    int end_index = (thread_id + 1) * DATA_SIZE / NUM_THREADS;

    int sum = 0;
    for (int i = start_index; i < end_index; i++) {
        sum += data[i];
    }

    results[thread_id] = sum;

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    srand(time(NULL));
    for (int i = 0; i < DATA_SIZE; i++) {
        data[i] = rand() % 100;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += results[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}