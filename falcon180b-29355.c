//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NUM 1000000

int isPrime(int num) {
    if (num <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int primes[MAX_NUM];
    int count = 0;
    int i, j;

    // Initialize all numbers as prime
    for (i = 2; i <= MAX_NUM; i++) {
        primes[i] = 1;
    }

    // Sieve of Eratosthenes
    for (i = 2; i * i <= MAX_NUM; i++) {
        if (primes[i]) {
            for (j = i * i; j <= MAX_NUM; j += i) {
                primes[j] = 0;
            }
        }
    }

    // Print prime numbers
    for (i = 2; i <= MAX_NUM; i++) {
        if (primes[i]) {
            printf("%d ", i);
            count++;
        }
        if (count == 10) {
            printf("\n");
            count = 0;
        }
    }

    return 0;
}