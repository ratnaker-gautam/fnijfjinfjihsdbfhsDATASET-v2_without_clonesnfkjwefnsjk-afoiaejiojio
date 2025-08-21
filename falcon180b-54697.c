//Falcon-180B DATASET v1.0 Category: Data mining ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_VALUE 1000000

int data[MAX_VALUE];
int result[NUM_THREADS];

void *runner(void *param) {
    int thread_id = *(int *) param;
    int start_index = thread_id * (MAX_VALUE / NUM_THREADS);
    int end_index = (thread_id + 1) * (MAX_VALUE / NUM_THREADS) - 1;
    int sum = 0;

    for (int i = start_index; i <= end_index; i++) {
        sum += data[i];
    }

    result[thread_id] = sum;

    return NULL;
}

int main() {
    int i;

    // Initialize data
    for (i = 0; i < MAX_VALUE; i++) {
        data[i] = i;
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, runner, &ids[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    printf("Thread 0 result: %d\n", result[0]);
    printf("Thread 1 result: %d\n", result[1]);
    printf("Thread 2 result: %d\n", result[2]);
    printf("Thread 3 result: %d\n", result[3]);

    return 0;
}