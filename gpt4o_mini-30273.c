//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 100000
#define ARRAY_SIZE 1000000

int array[ARRAY_SIZE];
long long sum = 0;
pthread_mutex_t mutex;

void* calculate_sum(void* thread_id) {
    long tid = (long)thread_id;
    long long local_sum = 0;

    for (int i = tid * (ARRAY_SIZE / NUM_THREADS); i < (tid + 1) * (ARRAY_SIZE / NUM_THREADS); i++) {
        local_sum += array[i];
    }

    // Lock mutex to safely update the global sum
    pthread_mutex_lock(&mutex);
    sum += local_sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void initialize_array() {
    srand(time(NULL)); // Seed random number generator
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Populate with random numbers
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);

    initialize_array();

    // Create threads
    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, calculate_sum, (void*)i) != 0) {
            fprintf(stderr, "Error creating thread %ld\n", i);
            return 1;
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return 1;
        }
    }

    printf("Total Sum: %lld\n", sum);
    pthread_mutex_destroy(&mutex);
    return 0;
}