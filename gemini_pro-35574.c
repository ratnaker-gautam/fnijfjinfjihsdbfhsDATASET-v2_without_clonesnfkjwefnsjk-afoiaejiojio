//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Define the maximum number of prime numbers to generate.
#define MAX_PRIMES 100

// Define the maximum value of a prime number to generate.
#define MAX_PRIME 10000

// Create an array to store the prime numbers.
uint64_t primes[MAX_PRIMES];

// Initialize the array of prime numbers.
void init_primes() {
    for (int i = 0; i < MAX_PRIMES; i++) {
        primes[i] = 0;
    }
}

// Generate the prime numbers.
void generate_primes() {
    // Initialize the first prime number to 2.
    primes[0] = 2;

    // Iterate over all the odd numbers up to the maximum prime number.
    for (uint64_t i = 3; i <= MAX_PRIME; i += 2) {
        // Check if the number is prime.
        int is_prime = 1;
        for (int j = 0; j < MAX_PRIMES && primes[j] != 0; j++) {
            if (i % primes[j] == 0) {
                is_prime = 0;
                break;
            }
        }

        // If the number is prime, add it to the array of prime numbers.
        if (is_prime) {
            primes[MAX_PRIMES - 1] = i;
        }
    }
}

// Print the prime numbers.
void print_primes() {
    for (int i = 0; i < MAX_PRIMES; i++) {
        if (primes[i] != 0) {
            printf("%llu\n", primes[i]);
        }
    }
}

// Main function.
int main() {
    // Initialize the array of prime numbers.
    init_primes();

    // Generate the prime numbers.
    generate_primes();

    // Print the prime numbers.
    print_primes();

    return 0;
}