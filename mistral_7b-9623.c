//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: visionary
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PRIMES 100
#define BUFFER_SIZE 100

typedef struct {
    int prime;
    int index;
} prime_t;

void sieve_of_eratosthenes(int *primes, int size) {
    int i, j, n;

    for (i = 0; i < size; ++i) {
        primes[i] = i;
    }

    for (i = 2; i * i <= size; ++i) {
        if (primes[i] != 0) {
            for (j = i * i; j <= size; j += i) {
                for (n = j; n >= i; n -= i) {
                    primes[n] = 0;
                }
            }
        }
    }
}

int main() {
    int seed;
    int *primes = NULL;
    int primes_count = 0;

    seed = time(NULL);
    srand(seed);

    primes = (int*) malloc(sizeof(int) * MAX_PRIMES);

    if (primes == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    sieve_of_eratosthenes(primes, MAX_PRIMES);

    printf("Randomly selected %d numbers to check for primality:\n", BUFFER_SIZE);

    for (int i = 0; i < BUFFER_SIZE; ++i) {
        int number = rand() % (MAX_PRIMES / 2) + (MAX_PRIMES / 2);
        int is_prime = 0;

        for (int j = 0; primes[j] != 0 && primes[j] <= number; ++j) {
            if (number % primes[j] == 0) {
                is_prime = 1;
                break;
            }
        }

        prime_t prime;
        prime.prime = number;
        prime.index = primes_count;

        if (!is_prime) {
            printf("Number %d is not prime.\n", number);
            primes[primes_count++] = number;
        } else {
            printf("Number %d is prime.\n", number);
        }
    }

    printf("Found %d prime numbers among the tested ones.\n", primes_count);

    free(primes);

    return 0;
}