//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_THREADS 4

// Function prototypes
void *prime_thread(void *arg);
bool is_prime(int num);

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS];
    int i;

    // Initialize thread arguments
    for (i = 0; i < NUM_THREADS; i++) {
        thread_args[i] = i * 1000000;
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, prime_thread, (void *)&thread_args[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

// Prime number generator function
void *prime_thread(void *arg) {
    int start = *(int *)arg;
    int end = start + 100000;
    int count = 0;

    for (int i = start; i < end; i++) {
        if (is_prime(i)) {
            count++;
        }
    }

    printf("Thread %d found %d prime numbers\n", start, count);
    return NULL;
}

// Check if a number is prime
bool is_prime(int num) {
    if (num <= 1) {
        return false;
    }

    for (int i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return false;
        }
    }

    return true;
}