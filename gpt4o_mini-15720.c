//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_FIB 10  // Maximum Fibonacci number to compute
#define NUM_THREADS MAX_FIB

pthread_mutex_t lock;
unsigned long long results[NUM_THREADS];

void* fibonacci(void* arg) {
    int n = *(int*)arg;
    unsigned long long fib_value;

    if (n <= 1) {
        fib_value = n; // Base case
    } else {
        int prev_n = n - 1;
        int prev_prev_n = n - 2;

        // Recursive calls to simulate Fibonacci calculation
        pthread_t thread1, thread2;
        pthread_create(&thread1, NULL, fibonacci, &prev_n);
        pthread_create(&thread2, NULL, fibonacci, &prev_prev_n);

        // Wait for both threads to finish and join results
        unsigned long long result1, result2;
        pthread_join(thread1, (void**)&result1);
        pthread_join(thread2, (void**)&result2);

        fib_value = result1 + result2; // Combine results
    }

    pthread_mutex_lock(&lock);
    results[n] = fib_value; // Store result in shared array
    pthread_mutex_unlock(&lock);

    pthread_exit((void*)fib_value); // Exiting thread with the result value
}

void compute_fibonacci(int n) {
    if (n < 0) {
        printf("Invalid Fibonacci index: %d\n", n);
        return;
    }

    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < n; i++) {
        pthread_create(&(threads[i]), NULL, fibonacci, (void*)&i);
    }

    for (int i = 0; i < n; i++) {
        pthread_join(threads[i], NULL); // Wait for all threads to complete
    }
}

int main() {
    pthread_mutex_init(&lock, NULL); // Initialize mutex

    printf("Calculating Fibonacci numbers up to F(%d):\n", MAX_FIB - 1);
    compute_fibonacci(NUM_THREADS);

    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Fibonacci of %d is: %llu\n", i, results[i]);
    }

    pthread_mutex_destroy(&lock); // Clean up mutex
    return 0;
}