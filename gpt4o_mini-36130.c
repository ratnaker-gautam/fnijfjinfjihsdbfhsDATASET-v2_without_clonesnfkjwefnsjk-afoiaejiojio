//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Total number of elements to sum
#define TOTAL_ELEMENTS 10000000
// Number of threads to use
#define NUMBER_OF_THREADS 4

// This array of integers will hold our data
int numbers[TOTAL_ELEMENTS];

// A shared variable to hold the result
long long global_sum = 0;
// A mutex to protect the global sum
pthread_mutex_t sum_mutex;

// Function to initialize our array with random numbers
void initialize_array() {
    for (int i = 0; i < TOTAL_ELEMENTS; i++) {
        numbers[i] = rand() % 100; // Random number from 0 to 99
    }
}

// The worker function that each thread will execute
void* sum_worker(void* arg) {
    int thread_id = *((int*)arg);
    long long local_sum = 0;
    int start = thread_id * (TOTAL_ELEMENTS / NUMBER_OF_THREADS);
    int end = (thread_id + 1) * (TOTAL_ELEMENTS / NUMBER_OF_THREADS);

    // Cheerfully summing up the slices
    for (int i = start; i < end; i++) {
        local_sum += numbers[i];
    }
    
    // Protecting the global sum with a mutex
    pthread_mutex_lock(&sum_mutex);
    global_sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);

    printf("Thread %d finished summing from %d to %d: local_sum = %lld\n", 
           thread_id, start, end - 1, local_sum);
    
    return NULL;
}

// Main function to run our cheerful summation
int main() {
    srand(time(NULL)); // Seed the random number generator
    initialize_array(); // Fill our array with random goodies!

    pthread_t threads[NUMBER_OF_THREADS];
    int thread_ids[NUMBER_OF_THREADS];

    // Initialize the mutex
    pthread_mutex_init(&sum_mutex, NULL);

    // Create threads to perform the summing
    for (int i = 0; i < NUMBER_OF_THREADS; i++) {
        thread_ids[i] = i;
        printf("Creating thread %d! Let's go summing!\n", i);
        if (pthread_create(&threads[i], NULL, sum_worker, &thread_ids[i]) != 0) {
            perror("Failed to create thread! Oh no!");
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUMBER_OF_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread %d has finished its joyful labor!\n", i);
    }

    // Output the final happy sum
    printf("Hooray! The grand total sum of the array is: %lld\n", global_sum);

    // Clean up the mutex
    pthread_mutex_destroy(&sum_mutex);

    return 0;
}