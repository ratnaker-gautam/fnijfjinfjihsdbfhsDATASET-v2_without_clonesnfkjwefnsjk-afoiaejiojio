//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5

typedef struct {
    int thread_id;
    int start;
    int end;
} ThreadData;

void* calculateSum(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int sum = 0;

    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }

    printf("Thread %d: Sum from %d to %d is %d\n", data->thread_id, data->start, data->end, sum);
    pthread_exit((void*)(long)sum);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];
    int threadIDs[NUM_THREADS];
    int range = 100;
    int segment = range / NUM_THREADS;
    int rc, totalSum = 0, *result;

    // Create threads to calculate sum in different ranges
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].thread_id = i + 1;
        threadData[i].start = i * segment + 1;
        threadData[i].end = (i == NUM_THREADS - 1) ? range : (i + 1) * segment;

        rc = pthread_create(&threads[i], NULL, calculateSum, (void*)&threadData[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread %d: %d\n", i + 1, rc);
            exit(EXIT_FAILURE);
        }
    }

    // Join threads to collect results
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], (void**)&result);
        totalSum += (long)result;
    }

    printf("Total sum from 1 to %d is %d\n", range, totalSum);

    // Cleanup and exit
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cancel(threads[i]);
    }

    pthread_exit(NULL);
}