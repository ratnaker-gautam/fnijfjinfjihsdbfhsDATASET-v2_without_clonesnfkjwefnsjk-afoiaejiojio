//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ELEMENTS 1000000
#define TARGET_SUM 1000

int array[NUM_ELEMENTS];
int result[NUM_THREADS] = {0};
pthread_mutex_t lock;

void *calculate_partial_sum(void *threadid) {
    long tid = (long)threadid;
    int start = tid * (NUM_ELEMENTS / NUM_THREADS);
    int end = (tid + 1) * (NUM_ELEMENTS / NUM_THREADS);
    
    int partial_sum = 0;
    for (int i = start; i < end; i++) {
        partial_sum += array[i];
    }

    // Locking while updating the global result to avoid race conditions
    pthread_mutex_lock(&lock);
    result[tid] = partial_sum;
    pthread_mutex_unlock(&lock);
    
    pthread_exit(NULL);
}

void fill_array() {
    srand(time(NULL));
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        array[i] = rand() % 100; // Filling with random numbers between 0 and 99
    }
}

int main() {
    fill_array();
    
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);
    
    printf("Launching threads to calculate partial sums...\n");
    
    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, calculate_partial_sum, (void *)i)) {
            fprintf(stderr, "Error creating thread %ld\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to complete
    for (long i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the total sum from partial results
    int total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += result[i];
    }

    printf("Total sum of array elements: %d\n", total_sum);
    
    // Checking if the sum is higher than TARGET_SUM
    if (total_sum > TARGET_SUM) {
        printf("Total sum exceeds the target sum of %d.\n", TARGET_SUM);
    } else {
        printf("Total sum is within the target sum of %d.\n", TARGET_SUM);
    }

    pthread_mutex_destroy(&lock);
    return EXIT_SUCCESS;
}