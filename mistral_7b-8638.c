//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: accurate
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PRIMES 10000

void sieve_of_eratosthenes(int *primes, int limit) {
    int i, j;
    bool composite[limit + 1];
    memset(composite, false, sizeof(composite));

    for (i = 0; i <= limit; i++) {
        primes[i] = i;
    }

    primes[0] = 2;
    primes[1] = 2;

    for (i = 2; i * i <= limit; i++) {
        if (!composite[i]) {
            for (j = i * i; j <= limit; j += i) {
                composite[j] = true;
            }
        }
    }

    int prime_count = 0;
    for (i = 0; prime_count < MAX_PRIMES && i <= limit; i++) {
        if (!composite[i]) {
            primes[prime_count++] = i;
        }
    }
}

int main(void) {
    int primes[MAX_PRIMES];
    int limit = 100000;

    srand(time(NULL));

    sieve_of_eratosthenes(primes, limit);

    printf("The first %d prime numbers are:\n", MAX_PRIMES);
    for (int i = 0; i < MAX_PRIMES; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");

    int target = rand() % (limit + 1);
    int index = 0;

    while (primes[index] != target) {
        index++;
    }

    printf("The number %d is %sprime\n", target,
           index < MAX_PRIMES ? "is" : "was");

    return EXIT_SUCCESS;
}