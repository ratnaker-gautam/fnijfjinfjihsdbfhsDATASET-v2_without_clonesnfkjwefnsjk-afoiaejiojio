//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <stdbool.h>

#define MAX_NUM 100000
#define THREADS 8

typedef struct {
    int start;
    int end;
    int *prime_count;
} ThreadData;

bool is_prime(int num) {
    if (num <= 1) return false;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return false;
    }
    return true;
}

void *count_primes(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int local_count = 0;

    for (int num = data->start; num <= data->end; num++) {
        if (is_prime(num)) {
            local_count++;
        }
    }

    *(data->prime_count) += local_count;
    pthread_exit(NULL);
}

int main() {
    printf("Let's find the prime numbers up to %d using multiple threads!\n", MAX_NUM);

    pthread_t threads[THREADS];
    ThreadData thread_data[THREADS];
    int prime_count = 0;
    int range_per_thread = MAX_NUM / THREADS;

    for (int i = 0; i < THREADS; i++) {
        thread_data[i].start = i * range_per_thread + 1;
        thread_data[i].end = (i == THREADS - 1) ? MAX_NUM : (i + 1) * range_per_thread;
        thread_data[i].prime_count = &prime_count;

        // Launch the thread
        if (pthread_create(&threads[i], NULL, count_primes, (void *)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total prime numbers found up to %d: %d\n", MAX_NUM, prime_count);

    return EXIT_SUCCESS;
}