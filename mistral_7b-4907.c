//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: thoughtful
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LIMIT 65536 // Maximum limit to find prime numbers
#define BUFFER_SIZE 100 // Buffer size for prime numbers array

void sieve_of_eratosthenes(int *primes, int limit) {
    bool is_prime[limit + 1];

    memset(is_prime, true, sizeof(bool) * (limit + 1));

    for (int p = 2; p * p <= limit; p++) {
        if (is_prime[p]) {
            for (int i = p * p; i <= limit; i += p) {
                is_prime[i] = false;
            }
        }
    }

    int index = 0;
    for (int i = 2; i <= limit; i++) {
        if (is_prime[i]) {
            primes[index++] = i;
        }
    }
}

int main() {
    srand(time(NULL));

    int primes[BUFFER_SIZE];
    int limit = MAX_LIMIT;

    printf("Generating prime numbers up to %d...\n", limit);
    clock_t start = clock();
    sieve_of_eratosthenes(primes, limit);
    clock_t end = clock();

    printf("Found %d prime numbers:\n", indexof(primes, 0, limit + 1) + 1);
    for (int i = 0; i < indexof(primes, 0, limit + 1); i++) {
        printf("%d ", primes[i]);
    }
    printf("\nElapsed time: %.2fs\n", (float)(end - start) / CLOCKS_PER_SEC);

    return 0;
}

int indexof(int *arr, int value, int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == value) {
            return i;
        }
    }
    return -1;
}