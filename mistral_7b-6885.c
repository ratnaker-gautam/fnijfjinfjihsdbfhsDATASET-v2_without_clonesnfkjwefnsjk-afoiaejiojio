//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_PRIMES 10000

void sieve_init(bool *sieve, int limit) {
    memset(sieve, true, sizeof(bool) * limit);
    sieve[0] = false;
    sieve[1] = false;

    for (int i = 2; i * i <= limit; i++) {
        if (sieve[i]) {
            for (int j = i * i; j <= limit; j += i) {
                sieve[j] = false;
            }
        }
    }
}

bool is_prime(int n) {
    if (n < 2) {
        return false;
    }

    bool prime[n + 1];
    sieve_init(prime, n);

    return prime[n];
}

int main() {
    clock_t start = clock();

    int count = 0;
    int primes[MAX_PRIMES];

    printf("The first %d prime numbers are:\n", MAX_PRIMES);

    int n = 2;
    while (count < MAX_PRIMES) {
        if (is_prime(n)) {
            primes[count] = n;
            count++;
        }
        n++;
    }

    for (int i = 0; i < MAX_PRIMES; i++) {
        printf("%d ", primes[i]);
    }

    printf("\n");
    clock_t end = clock();
    double elapsed_seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Computation time: %.12fs\n", elapsed_seconds);

    return 0;
}