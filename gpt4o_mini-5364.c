//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define MAX 100000  // Define the upper limit to check for prime numbers
#define THREAD_COUNT 4  // Number of threads to use

pthread_mutex_t lock;  // Mutex for thread synchronization
int prime_count = 0;   // Total count of prime numbers found

// Function to check if a number is prime
int is_prime(int number) {
    if (number <= 1) return 0;
    if (number <= 3) return 1;
    if (number % 2 == 0 || number % 3 == 0) return 0;

    for (int i = 5; i <= sqrt(number); i += 6) {
        if (number % i == 0 || number % (i + 2) == 0) {
            return 0;
        }
    }
    return 1;
}

// The worker function to be executed by each thread
void* find_primes(void* arg) {
    int id = *((int*)arg);
    int lower_limit = (MAX / THREAD_COUNT) * id;
    int upper_limit = (MAX / THREAD_COUNT) * (id + 1);

    // Loop through the range assigned to this thread
    for (int num = lower_limit; num < upper_limit; num++) {
        if (is_prime(num)) {
            pthread_mutex_lock(&lock); // Acquire lock before modifying shared resource
            prime_count++;  // Increment the global prime count
            pthread_mutex_unlock(&lock); // Release lock
        }
    }
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[THREAD_COUNT];
    int thread_ids[THREAD_COUNT];
    
    // Initialize mutex
    pthread_mutex_init(&lock, NULL);

    // Create and launch threads
    for (int i = 0; i < THREAD_COUNT; i++) {
        thread_ids[i] = i;  // Store thread ID
        if (pthread_create(&threads[i], NULL, find_primes, &thread_ids[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Join threads to ensure completion
    for (int i = 0; i < THREAD_COUNT; i++) {
        if (pthread_join(threads[i], NULL)) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return 1;
        }
    }

    // Clean up the mutex
    pthread_mutex_destroy(&lock);

    // Output the results
    printf("Total prime numbers between 1 and %d: %d\n", MAX, prime_count);
    
    return 0;
}