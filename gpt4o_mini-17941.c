//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>

#define MAX_PRIMES 100
#define MAX_THREADS 4

// Structure to hold thread data
typedef struct {
    int limit;
    int thread_id;
    int *primes;
    int *count;
    pthread_mutex_t *lock;
} ThreadData;

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

// Function to find and store prime numbers
void* find_primes(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int start = (data->limit / MAX_THREADS) * data->thread_id;
    int end = (data->limit / MAX_THREADS) * (data->thread_id + 1);

    // Ensure the thread covers the right range
    if (data->thread_id == MAX_THREADS - 1) {
        end = data->limit;
    }

    for (int i = start; i < end; i++) {
        if (is_prime(i)) {
            pthread_mutex_lock(data->lock);
            if (*(data->count) < MAX_PRIMES) {
                data->primes[*(data->count)] = i;
                (*(data->count))++;
            }
            pthread_mutex_unlock(data->lock);
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData threadData[MAX_THREADS];
    int primes[MAX_PRIMES];
    int prime_count = 0;
    pthread_mutex_t lock;

    // Initialize the mutex
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }

    int limit = 1000; // Set limit for prime generation

    // Create threads
    for (int i = 0; i < MAX_THREADS; i++) {
        threadData[i].limit = limit;
        threadData[i].thread_id = i;
        threadData[i].primes = primes;
        threadData[i].count = &prime_count;
        threadData[i].lock = &lock;

        if (pthread_create(&threads[i], NULL, find_primes, (void *)&threadData[i]) != 0) {
            printf("Error creating thread %d\n", i);
            return 1;
        }
    }

    // Join threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display the results
    printf("Found %d prime numbers:\n", prime_count);
    for (int i = 0; i < prime_count; i++) {
        printf("%d ", primes[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }
    printf("\n");

    // Clean up
    pthread_mutex_destroy(&lock);
    return 0;
}