//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX 1000000

int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int primes[MAX];
    int count = 0;
    int i, j, k;
    int seed;

    // Fill array with 1s
    for (i = 0; i < MAX; i++) {
        primes[i] = 1;
    }

    // Sieve of Eratosthenes
    for (i = 2; i <= sqrt(MAX); i++) {
        if (primes[i]) {
            for (j = i*i; j <= MAX; j += i) {
                primes[j] = 0;
            }
        }
    }

    // Fill array with prime numbers
    for (i = 2; i <= MAX; i++) {
        if (primes[i]) {
            primes[count++] = i;
        }
    }

    printf("Enter the number of prime numbers you want to generate: ");
    scanf("%d", &k);

    srand(time(NULL));
    seed = rand() % count;

    for (i = 0; i < k; i++) {
        printf("%d\n", primes[seed]);
        seed = (seed + 1) % count;
    }

    return 0;
}