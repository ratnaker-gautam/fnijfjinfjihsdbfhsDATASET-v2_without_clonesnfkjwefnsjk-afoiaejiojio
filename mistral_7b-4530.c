//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: rigorous
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000001

void sieve_init(bool *sieve, int limit) {
    for (int i = 0; i < limit; i++) {
        sieve[i] = true;
    }
    sieve[0] = false;
    sieve[1] = false;
}

void sieve_eratosthenes(bool *sieve, int limit) {
    if (sieve[2]) {
        for (int i = 2 * 2; i < limit; i += 2) {
            if (sieve[i]) {
                for (int j = i * i; j < limit; j += i << 1) {
                    sieve[j] = false;
                }
            }
        }

        if (sieve[3]) {
            for (int i = 3 * 3; i < limit; i += 3) {
                if (sieve[i]) {
                    for (int j = i * i; j < limit; j += i << 2) {
                        sieve[j] = false;
                    }
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    bool *sieve = malloc(sizeof(bool) * (MAX + 1));
    if (!sieve) {
        perror("Memory allocation failed");
        return 1;
    }

    sieve_init(sieve, MAX);
    sieve_eratosthenes(sieve, MAX);

    int limit = 100;
    printf("Prime numbers up to %d:\n", limit);

    for (int i = 2; i < limit; i++) {
        if (sieve[i]) {
            printf("%d ", i);
        }
    }
    printf("\n");

    free(sieve);
    return 0;
}