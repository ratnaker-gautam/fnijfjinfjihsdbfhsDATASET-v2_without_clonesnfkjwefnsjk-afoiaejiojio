//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

// Structure to store the range of numbers to be checked for primality
typedef struct {
    int start;
    int end;
} range_t;

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }

    for (int i = 2; i <= n / 2; ++i) {
        if (n % i == 0) {
            return 0;
        }
    }

    return 1;
}

// Function to generate prime numbers in a given range
void *generate_primes(void *arg) {
    range_t *range = (range_t *)arg;

    for (int i = range->start; i <= range->end; ++i) {
        if (is_prime(i)) {
            printf("%d ", i);
        }
    }

    return NULL;
}

int main() {
    // Create an array of ranges
    range_t ranges[NUM_THREADS];
    int range_size = 100000 / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; ++i) {
        ranges[i].start = i * range_size;
        ranges[i].end = (i + 1) * range_size - 1;
    }

    // Create an array of threads
    pthread_t threads[NUM_THREADS];

    // Create the threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_create(&threads[i], NULL, generate_primes, &ranges[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    printf("\n");

    return 0;
}