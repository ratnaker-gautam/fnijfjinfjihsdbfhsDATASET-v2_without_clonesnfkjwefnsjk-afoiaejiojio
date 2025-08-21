//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000
#define MAX_VALUE 1000000

int shared_data[NUM_THREADS];
pthread_mutex_t mutex;

void *thread_function(void *arg) {
    int thread_id = *((int *) arg);
    int start_value = thread_id * MAX_VALUE / NUM_THREADS;
    int end_value = (thread_id + 1) * MAX_VALUE / NUM_THREADS;

    for (int i = start_value; i < end_value; i++) {
        pthread_mutex_lock(&mutex);
        shared_data[thread_id] += i;
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    pthread_mutex_init(&mutex, NULL);

    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, (void *) &thread_ids[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Shared data:\n");
    for (i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d: %d\n", i, shared_data[i]);
    }

    pthread_mutex_destroy(&mutex);

    return 0;
}