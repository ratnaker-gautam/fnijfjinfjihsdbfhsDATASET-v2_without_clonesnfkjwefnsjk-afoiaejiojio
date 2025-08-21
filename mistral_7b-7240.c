//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: lively
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_PRIMES 1000
#define LINE_LENGTH 100

void sieve_of_eratosthenes(int *primes, int limit) {
    int i, j, count = 0;
    bool is_composite[limit + 1];

    memset(is_composite, false, sizeof(is_composite));

    for (i = 2; i <= limit; i++) {
        if (!is_composite[i]) {
            primes[count++] = i;
            if (count == MAX_PRIMES) return;

            for (j = i * i; j <= limit; j += i)
                is_composite[j] = true;
        }
    }
}

void print_primes(int *primes, int count) {
    int i;

    printf("\nFirst %d prime numbers are:\n", count);
    for (i = 0; i < count; i++)
        printf("%d ", primes[i]);
    printf("\n");
}

int main() {
    int *primes, i;

    srand(time(NULL));

    primes = (int *) calloc(MAX_PRIMES, sizeof(int));
    if (!primes) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    printf("Generating prime numbers using Sieve of Eratosthenes algorithm...\n");

    clock_t start = clock();
    sieve_of_eratosthenes(primes, 100000);
    clock_t end = clock();

    print_primes(primes, MAX_PRIMES);

    printf("Time taken: %.2f seconds.\n", (float)(end - start) / CLOCKS_PER_SEC);

    free(primes);

    return 0;
}