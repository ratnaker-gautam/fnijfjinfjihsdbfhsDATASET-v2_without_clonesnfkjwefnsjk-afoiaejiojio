//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX_NUMBER 1000000

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1) {
        return FALSE;
    }
    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

int main() {
    srand(time(NULL));
    int max_prime = MAX_NUMBER;
    int prime_count = 0;
    int primes[MAX_NUMBER];

    // Fill array with numbers from 2 to MAX_NUMBER
    for (int i = 0; i < MAX_NUMBER; i++) {
        primes[i] = i + 2;
    }

    // Shuffle the array
    for (int i = 0; i < MAX_NUMBER; i++) {
        int j = rand() % MAX_NUMBER;
        int temp = primes[i];
        primes[i] = primes[j];
        primes[j] = temp;
    }

    // Find primes
    for (int i = 0; i < MAX_NUMBER; i++) {
        if (is_prime(primes[i])) {
            prime_count++;
        }
    }

    // Print results
    printf("Found %d prime numbers out of %d\n", prime_count, MAX_NUMBER);

    return 0;
}