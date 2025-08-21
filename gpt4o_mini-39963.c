//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define MAX_LIMIT 10000
#define NUM_THREADS 4

typedef struct {
    int start;
    int end;
    int* primes;
    int* count;
} ThreadData;

void* find_primes(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int prime_count = 0;
    
    for (int num = data->start; num <= data->end; num++) {
        int is_prime = 1;
        if (num < 2) {
            is_prime = 0;
        } else {
            for (int i = 2; i <= sqrt(num); i++) {
                if (num % i == 0) {
                    is_prime = 0;
                    break;
                }
            }
        }
        
        if (is_prime) {
            data->primes[prime_count++] = num;
        }
    }
    
    *data->count += prime_count;
    pthread_exit(NULL);
}

int main() {
    int* primes = malloc(MAX_LIMIT * sizeof(int));
    if (primes == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int count[NUM_THREADS] = {0};
    int range = MAX_LIMIT / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start = i * range + 1;
        thread_data[i].end = (i + 1) * range;
        thread_data[i].primes = primes + (i * range); // unique space in the prime array
        thread_data[i].count = &count[i];

        if (pthread_create(&threads[i], NULL, find_primes, (void*)&thread_data[i])) {
            fprintf(stderr, "Error creating thread\n");
            free(primes);
            return 1;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Collect total primes count
    int total_count = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_count += count[i];
    }

    // Output the primes
    printf("Total Prime Numbers between 1 and %d: %d\n", MAX_LIMIT, total_count);
    printf("Prime Numbers: ");
    for (int i = 0; i < total_count; i++) {
        if (i > 0) printf(", ");
        printf("%d", primes[i]);
    }
    printf("\n");

    free(primes);
    return 0;
}