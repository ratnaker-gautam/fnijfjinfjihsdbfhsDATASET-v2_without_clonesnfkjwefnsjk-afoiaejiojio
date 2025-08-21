//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PRIMES 10000
#define MAX_NUMBERS 1000000

int is_prime(int n);
void generate_primes(int primes[], int count);

int main() {
    int primes[MAX_PRIMES];
    int count = 0;
    int i, j, n;
    int seed = time(NULL);
    srand(seed);

    printf("Generating %d prime numbers...\n", MAX_PRIMES);

    for (i = 2; count < MAX_PRIMES; i++) {
        if (is_prime(i)) {
            primes[count++] = i;
        }
    }

    printf("Done! The first %d prime numbers are:\n", count);
    for (i = 0; i < count; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");

    return 0;
}

int is_prime(int n) {
    int i;
    if (n <= 1) {
        return 0;
    }
    for (i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

void generate_primes(int primes[], int count) {
    int i, j, n;
    for (i = 2; count < MAX_PRIMES; i++) {
        if (is_prime(i)) {
            primes[count++] = i;
        }
    }
}