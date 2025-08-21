//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

int array[ARRAY_SIZE];
long long sum = 0;
pthread_mutex_t mutex;

void* calculate_partial_sum(void* arg) {
    int thread_id = *((int*)arg);
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    int start_index = thread_id * chunk_size;
    int end_index = (thread_id + 1) * chunk_size;

    long long partial_sum = 0;
    for (int i = start_index; i < end_index; i++) {
        partial_sum += array[i];
    }

    pthread_mutex_lock(&mutex);
    sum += partial_sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void initialize_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Surprise! Let’s initialize the array with random numbers!
    initialize_array();

    // Surprise! We have a mutex to guard the shared sum variable.
    pthread_mutex_init(&mutex, NULL);

    // Surprise! Create threads to calculate sums concurrently.
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_partial_sum, (void*)&thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Surprise! Wait for all threads to finish.
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Surprise! The sum of the array is: 
    printf("The sum of the array is: %lld\n", sum);

    // Clean up the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}