//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int array[ARRAY_SIZE];
long long sum = 0;
pthread_mutex_t mutex;

void *calculate_partial_sum(void *arg) {
    int thread_id = *((int *)arg);
    long long local_sum = 0;
    int start_index = thread_id * (ARRAY_SIZE / NUM_THREADS);
    int end_index = (thread_id + 1) * (ARRAY_SIZE / NUM_THREADS);

    for (int i = start_index; i < end_index; i++) {
        local_sum += array[i];
    }

    // Locking to prevent race conditions
    pthread_mutex_lock(&mutex);
    sum += local_sum;
    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

void initialize_array() {
    printf("Initializing array with random numbers...\n");
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Let's say we fill it with numbers 0-99
    }
    printf("Done initializing!\n");
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);

    initialize_array();

    printf("Starting sum calculation with %d threads!\n", NUM_THREADS);
    clock_t begin = clock();

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_partial_sum, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Waiting for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("Failed to join thread");
            return 1;
        }
    }

    clock_t end = clock();
    double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;

    printf("Total sum: %lld\n", sum);
    printf("Calculation completed in %f seconds!\n", time_spent);

    pthread_mutex_destroy(&mutex);
    return 0;
}