//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads to use
#define MAX_THREADS 8

// Define the maximum number of primes to generate
#define MAX_PRIMES 1000000

// Define the structure of a prime number range
typedef struct {
    int start;
    int end;
} prime_range_t;

// Define the mutex for protecting the shared prime count
pthread_mutex_t prime_count_mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the condition variable for waiting for the prime count to be updated
pthread_cond_t prime_count_cond = PTHREAD_COND_INITIALIZER;

// Define the global prime count
int prime_count = 0;

// Define the function to be executed by each thread
void *prime_generator(void *arg) {
    // Get the prime range from the argument
    prime_range_t *range = (prime_range_t *)arg;

    // Iterate over the range of numbers
    for (int i = range->start; i <= range->end; i++) {
        // Check if the number is prime
        int is_prime = 1;
        for (int j = 2; j <= i / 2; j++) {
            if (i % j == 0) {
                is_prime = 0;
                break;
            }
        }

        // If the number is prime, increment the prime count
        if (is_prime) {
            pthread_mutex_lock(&prime_count_mutex);
            prime_count++;
            pthread_mutex_unlock(&prime_count_mutex);
        }
    }

    // Signal that the thread is finished
    pthread_cond_signal(&prime_count_cond);

    // Return NULL to indicate success
    return NULL;
}

int main() {
    // Create the thread pool
    pthread_t threads[MAX_THREADS];

    // Create the prime range for each thread
    prime_range_t ranges[MAX_THREADS];
    int range_size = MAX_PRIMES / MAX_THREADS;
    for (int i = 0; i < MAX_THREADS; i++) {
        ranges[i].start = i * range_size + 1;
        ranges[i].end = (i + 1) * range_size;
    }

    // Create the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, prime_generator, &ranges[i]);
    }

    // Wait for all the threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the prime count
    printf("The number of primes found is: %d\n", prime_count);

    return 0;
}