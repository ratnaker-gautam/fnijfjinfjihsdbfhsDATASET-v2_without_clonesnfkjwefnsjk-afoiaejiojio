//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 8
#define MAX_PRIME_SIZE 1000000

typedef struct {
    unsigned long long start;
    unsigned long long end;
    unsigned long long *primes;
    size_t *prime_count;
} ThreadData;

void *sieve_of_eratosthenes(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    unsigned long long *primes = data->primes;
    size_t *prime_count = data->prime_count;

    unsigned long long start = data->start;
    unsigned long long end = data->end;

    // Sieve of Eratosthenes
    bool *is_prime = calloc((end - start + 1) / 2, sizeof(bool));
    if (!is_prime) {
        perror("calloc");
        pthread_exit(NULL);
    }

    for (unsigned long long i = start; i <= end; i += 2) {
        if ((i + 1) / 2 < start || (i + 1) / 2 > end) {
            continue;
        }
        is_prime[(i - start + 1) / 2] = true;
    }

    for (unsigned long long i = 3; i * i <= end; i += 2) {
        if (!is_prime[i / 2]) {
            continue;
        }

        for (unsigned long long j = i * i; j <= end; j += i + i) {
            if ((j + 1) / 2 < start || (j + 1) / 2 > end) {
                continue;
            }
            is_prime[(j - start + 1) / 2] = false;
        }
    }

    *prime_count = 0;
    for (unsigned long long i = start; i <= end; i += 2) {
        if ((i + 1) / 2 < start || (i + 1) / 2 > end) {
            continue;
        }

        if (is_prime[(i - start + 1) / 2]) {
            primes[(*prime_count)++] = i;
        }
    }

    free(is_prime);

    pthread_exit(NULL);
}

int main() {
    unsigned long long start = 3;
    unsigned long long end = MAX_PRIME_SIZE;

    unsigned long long *primes = malloc(sizeof(unsigned long long) * MAX_PRIME_SIZE);
    if (!primes) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    size_t prime_count = 0;

    unsigned long long range = (end - start) / MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    clock_t start_time = clock();

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].start = start + range * i;
        thread_data[i].end = start + range * (i + 1) - 1;
        thread_data[i].primes = primes;
        thread_data[i].prime_count = &prime_count;

        pthread_create(&threads[i], NULL, sieve_of_eratosthenes, &thread_data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end_time = clock();

    double execution_time = ((double)end_time - start_time) / CLOCKS_PER_SEC;

    printf("Found %zu prime numbers up to %llu in %.6f seconds.\n", prime_count, end, execution_time);

    free(primes);

    return EXIT_SUCCESS;
}