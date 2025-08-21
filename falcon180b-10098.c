//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 10000000
#define MAX_PRIMES 10000

int is_prime(int n);

int main() {
    int num_primes = 0;
    int primes[MAX_PRIMES];
    int i, j, n;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Initialize the array of primes
    for (i = 0; i < MAX_PRIMES; i++) {
        primes[i] = rand() % MAX_NUM;
    }

    // Sort the array of primes
    for (i = 0; i < MAX_PRIMES; i++) {
        for (j = i + 1; j < MAX_PRIMES; j++) {
            if (primes[i] > primes[j]) {
                int temp = primes[i];
                primes[i] = primes[j];
                primes[j] = temp;
            }
        }
    }

    // Print the array of primes
    printf("Prime numbers:\n");
    for (i = 0; i < MAX_PRIMES; i++) {
        if (is_prime(primes[i])) {
            printf("%d ", primes[i]);
            num_primes++;
        }
        if (num_primes == 10) {
            break;
        }
    }

    return 0;
}

int is_prime(int n) {
    int i;
    if (n <= 1) {
        return 0; // Not a prime
    }
    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0; // Not a prime
        }
    }
    return 1; // Prime
}