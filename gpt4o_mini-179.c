//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int array[ARRAY_SIZE];
long long sum = 0;
pthread_mutex_t mutex;

void* calculate_partial_sum(void* thread_id) {
    long tid = (long)thread_id;
    long long local_sum = 0;

    int segment_size = ARRAY_SIZE / NUM_THREADS;
    int start = tid * segment_size;
    int end = (tid + 1) * segment_size;

    for (int i = start; i < end; i++) {
        local_sum += array[i];
    }

    pthread_mutex_lock(&mutex);
    sum += local_sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void initialize_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;  // Fill the array with random numbers
    }
}

int main() {
    srand(time(NULL));
    initialize_array();

    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);

    // Timing the summation process
    clock_t start = clock();

    // Create threads
    for (long i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, calculate_partial_sum, (void*)i);
    }

    // Join threads
    for (long i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Total Sum: %lld\n", sum);
    printf("Time taken: %f seconds\n", time_spent);

    pthread_mutex_destroy(&mutex);
    return 0;
}