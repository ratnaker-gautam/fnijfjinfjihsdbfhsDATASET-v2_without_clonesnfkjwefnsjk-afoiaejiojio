//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: mathematical
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_LIMIT 1000000

void sieve_init(bool *sieve, int limit) {
    for (int i = 0; i <= limit; i++) {
        sieve[i] = true;
    }
    sieve[0] = false;
    sieve[1] = false;
}

void sieve_generate(bool *sieve, int limit) {
    for (int p = 2; p * p <= limit; p++) {
        if (sieve[p]) {
            for (int i = p * p; i <= limit; i += p) {
                sieve[i] = false;
            }
        }
    }
}

void print_primes(bool *sieve, int limit) {
    for (int i = 2; i <= limit; i++) {
        if (sieve[i]) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

int main() {
    bool *sieve;

    sieve = (bool *)malloc((MAX_LIMIT + 1) * sizeof(bool));
    if (sieve == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    sieve_init(sieve, MAX_LIMIT);
    sieve_generate(sieve, MAX_LIMIT);
    print_primes(sieve, MAX_LIMIT);

    free(sieve);

    return 0;
}