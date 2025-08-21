//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_THREADS 8
#define JOBS_PER_THREAD 100

typedef struct {
    int start;
    int end;
    pthread_mutex_t *lock;
    int *primes;
    int *count;
} ThreadData;

bool is_prime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;

    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0)
            return false;
    }
    return true;
}

void* generate_primes(void* arg) {
    ThreadData *data = (ThreadData*) arg;
    int local_count = 0;

    for (int num = data->start; num < data->end; num++) {
        if (is_prime(num)) {
            pthread_mutex_lock(data->lock);
            data->primes[(*data->count)++] = num;
            pthread_mutex_unlock(data->lock);
            local_count++;
        }
    }
    
    printf("Thread finished processing range [%d - %d) and found %d primes.\n", data->start, data->end, local_count);
    return NULL;
}

int main() {
    int total_primes = 0;
    int primes[INT_MAX / 2]; // Generate primes up to INT_MAX/2 for storage
    pthread_mutex_t lock;
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    pthread_mutex_init(&lock, NULL);

    int range_size = INT_MAX / (2 * MAX_THREADS); // Divide the range among threads

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].start = i * range_size + 1;
        thread_data[i].end = (i + 1) * range_size;
        thread_data[i].lock = &lock;
        thread_data[i].primes = primes;
        thread_data[i].count = &total_primes;

        if (pthread_create(&threads[i], NULL, generate_primes, (void*)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Join threads back to the main thread
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nTotal prime numbers found: %d\n", total_primes);
    
    printf("Generated primes:\n");
    for (int i = 0; i < total_primes; i++) {
        printf("%d ", primes[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }

    pthread_mutex_destroy(&lock);
    return 0;
}