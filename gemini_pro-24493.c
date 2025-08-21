//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: paranoid
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_PRIME_COUNT 1000000
#define MAX_PRIME_SIZE 10000000

// Prime numbers
bool primes[MAX_PRIME_COUNT];
unsigned int prime_count = 0;

// Prime generation functions
void sieve_of_eratosthenes() {
    memset(primes, true, sizeof(primes));

    primes[0] = false;
    primes[1] = false;

    for (unsigned int i = 2; i < MAX_PRIME_COUNT; i++) {
        if (primes[i]) {
            for (unsigned int j = i * i; j < MAX_PRIME_COUNT; j += i) {
                primes[j] = false;
            }
        }
    }
}

bool is_prime(unsigned int n) {
    if (n < 2) {
        return false;
    }

    if (n < MAX_PRIME_COUNT) {
        return primes[n];
    }

    for (unsigned int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return false;
        }
    }

    return true;
}

// Prime factorization functions
unsigned int* prime_factors(unsigned int n, unsigned int* count) {
    *count = 0;

    unsigned int* factors = malloc(MAX_PRIME_SIZE * sizeof(unsigned int));

    for (unsigned int i = 2; i * i <= n; i++) {
        while (n % i == 0) {
            factors[(*count)++] = i;
            n /= i;
        }
    }

    if (n > 1) {
        factors[(*count)++] = n;
    }

    return factors;
}

// Prime number generator
unsigned int* generate_primes(unsigned int count, unsigned int* actual_count) {
    *actual_count = 0;

    unsigned int* primes = malloc(count * sizeof(unsigned int));

    for (unsigned int i = 2; *actual_count < count; i++) {
        if (is_prime(i)) {
            primes[(*actual_count)++] = i;
        }
    }

    return primes;
}

// Main function
int main() {
    // Initialize the prime numbers
    sieve_of_eratosthenes();

    // Get the input
    unsigned int count;

    printf("Enter the number of prime numbers to generate: ");
    scanf("%u", &count);

    // Generate the prime numbers
    unsigned int actual_count;
    unsigned int* primes = generate_primes(count, &actual_count);

    // Print the prime numbers
    printf("The first %u prime numbers are:\n", actual_count);

    for (unsigned int i = 0; i < actual_count; i++) {
        printf("%u ", primes[i]);
    }

    printf("\n");

    // Free the allocated memory
    free(primes);

    return 0;
}