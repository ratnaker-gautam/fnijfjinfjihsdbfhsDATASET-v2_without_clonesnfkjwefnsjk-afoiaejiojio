//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int shared_array[ARRAY_SIZE];
long long results[NUM_THREADS];

void* compute_sum(void* threadid) {
    long tid = (long)threadid;
    long long local_sum = 0;

    for (long i = tid * (ARRAY_SIZE / NUM_THREADS); 
                 i < (tid + 1) * (ARRAY_SIZE / NUM_THREADS); 
                 i++) {
        local_sum += shared_array[i];
    }

    results[tid] = local_sum;
    pthread_exit(NULL);
}

void initialize_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        shared_array[i] = rand() % 100;  // populating with random numbers
    }
}

long long calculate_total_sum() {
    long long total_sum = 0;

    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += results[i];
    }

    return total_sum;
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    initialize_array(); // Initialize the shared array
    
    pthread_t threads[NUM_THREADS];
    
    // Create threads
    for (long t = 0; t < NUM_THREADS; t++) {
        int rc = pthread_create(&threads[t], NULL, compute_sum, (void*)t);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (long t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    long long total_sum = calculate_total_sum();
    printf("Total sum of the array is: %lld\n", total_sum);

    pthread_exit(NULL);
}