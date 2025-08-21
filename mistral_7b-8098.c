//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: high level of detail
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX 101 // Maximum number to check for primality
#define SQRT_MAX (sqrt(MAX) + 1) // Square root of max number for efficient check

bool isPrime(int num) {
    if (num <= 1) {
        return false;
    }

    // Check for divisibility by small numbers up to square root
    for (int i = 2; i <= SQRT_MAX; i++) {
        if (num % i == 0) {
            return false;
        }
    }

    // If not divisible by any number up to square root, then it's prime
    return true;
}

int main() {
    // Seed the random number generator for unpredictable output
    srand(time(NULL));

    printf("Prime numbers between 1 and 100:\n");

    // Array to store generated prime numbers
    int primes[MAX];

    // Initialize first prime number in the array
    primes[0] = 2;
    int primeIndex = 1;

    // Generate prime numbers using a while loop
    int num = 3; // Starting from 3 since 0 and 1 are not prime
    while (primeIndex < MAX) {
        if (isPrime(num)) {
            primes[primeIndex] = num;
            primeIndex++;
        }
        num += 2; // Check next odd number
    }

    // Print out the generated prime numbers
    for (int i = 0; i < MAX; i++) {
        printf("%d ", primes[i]);
    }

    printf("\n");

    return 0;
}