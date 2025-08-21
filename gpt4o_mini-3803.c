//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 8

int array[ARRAY_SIZE];
long long sum = 0;
pthread_mutex_t sum_mutex;

// Function to generate random numbers in the array
void fill_array_random() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

// Thread function to calculate the sum of a portion of the array
void *partial_sum(void *arg) {
    int thread_id = *((int *)arg);
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    int start = thread_id * chunk_size;
    int end = (thread_id + 1) * chunk_size;

    long long local_sum = 0;
    
    for (int i = start; i < end; i++) {
        local_sum += array[i];
    }

    // Lock the mutex before updating the global sum
    pthread_mutex_lock(&sum_mutex);
    sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);

    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for randomness
    fill_array_random(); // Fill the array with random numbers

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    pthread_mutex_init(&sum_mutex, NULL);

    // Create threads for summing portions of the array
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, partial_sum, (void *)&thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(1);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&sum_mutex);

    printf("Total Sum: %lld\n", sum); // Print the total sum

    return 0;
}