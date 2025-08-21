//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_FIB 20

long long fib_results[MAX_FIB + 1];  // Array to hold Fibonacci numbers
pthread_mutex_t lock;                 // Mutex for synchronizing access to fib_results

void *calculate_fibonacci(void *threadid) {
    long tid = (long)threadid;
    long start = (MAX_FIB / NUM_THREADS) * tid;
    long end = (MAX_FIB / NUM_THREADS) * (tid + 1);
    
    if (tid == NUM_THREADS - 1) {
        end = MAX_FIB; // Last thread processes the remaining numbers
    }

    for (long i = start; i < end; i++) {
        long long fib;
        if (i == 0) {
            fib = 0;
        } else if (i == 1) {
            fib = 1;
        } else {
            fib = fib_results[i - 1] + fib_results[i - 2];
        }

        // Locking the section to safely update the shared array
        pthread_mutex_lock(&lock);
        fib_results[i] = fib;
        pthread_mutex_unlock(&lock);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);

    // Create threads to calculate Fibonacci numbers
    for (long i = 0; i < NUM_THREADS; i++) {
        printf("Creating thread %ld\n", i);
        pthread_create(&threads[i], NULL, calculate_fibonacci, (void *)i);
    }

    // Wait for all threads to complete
    for (long i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display Fibonacci numbers
    printf("Fibonacci numbers up to %d:\n", MAX_FIB);
    for (int i = 0; i <= MAX_FIB; i++) {
        printf("Fib(%d) = %lld\n", i, fib_results[i]);
    }

    // Clean up
    pthread_mutex_destroy(&lock);
    pthread_exit(NULL);
}