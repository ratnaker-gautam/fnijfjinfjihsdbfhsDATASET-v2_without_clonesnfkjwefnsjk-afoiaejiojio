//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NUMBER 1000000

bool is_prime(int n) {
    if (n <= 1) {
        return false;
    }
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int num_primes = 0;
    int primes[MAX_NUMBER];
    int i;

    // Initialize all numbers as prime
    for (i = 2; i <= MAX_NUMBER; i++) {
        primes[i] = 1;
    }

    // Sieve of Eratosthenes
    for (i = 2; i <= sqrt(MAX_NUMBER); i++) {
        if (primes[i]) {
            for (int j = i * i; j <= MAX_NUMBER; j += i) {
                primes[j] = 0;
            }
        }
    }

    // Count the number of primes
    for (i = 2; i <= MAX_NUMBER; i++) {
        if (primes[i]) {
            num_primes++;
        }
    }

    // Print the prime numbers
    printf("Number of prime numbers: %d\n", num_primes);
    printf("Prime numbers:\n");
    for (i = 2; i <= MAX_NUMBER; i++) {
        if (primes[i]) {
            printf("%d ", i);
        }
    }

    return 0;
}