//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: multi-threaded
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Structure to hold a range of numbers to be checked for primality
typedef struct {
    unsigned long long start;
    unsigned long long end;
} Range;

// Mutex to protect the shared prime count
pthread_mutex_t mutex;

// Global variable to store the count of prime numbers found
unsigned long long prime_count = 0;

// Function to check if a number is prime
bool is_prime(unsigned long long n) {
    if (n <= 1) {
        return false;
    }
    if (n % 2 == 0 && n != 2) {
        return false;
    }
    for (unsigned long long i = 3; i <= n / 2; i += 2) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to generate prime numbers within a given range
void *generate_primes(void *arg) {
    // Get the range of numbers to check
    Range *range = (Range *)arg;

    // Check each number in the range for primality
    for (unsigned long long i = range->start; i <= range->end; i++) {
        if (is_prime(i)) {
            // Increment the prime count
            pthread_mutex_lock(&mutex);
            prime_count++;
            pthread_mutex_unlock(&mutex);
        }
    }

    // Free the memory allocated for the range
    free(range);

    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create a thread pool
    pthread_t threads[8];

    // Create a range of numbers to check for each thread
    Range ranges[8];
    unsigned long long start = 2;
    unsigned long long end = 1000000000;
    unsigned long long range_size = (end - start) / 8;
    for (int i = 0; i < 8; i++) {
        ranges[i].start = start + i * range_size;
        ranges[i].end = start + (i + 1) * range_size - 1;
    }

    // Create the threads
    for (int i = 0; i < 8; i++) {
        pthread_create(&threads[i], NULL, generate_primes, &ranges[i]);
    }

    // Join the threads
    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Print the count of prime numbers found
    printf("Prime count: %llu\n", prime_count);

    return 0;
}