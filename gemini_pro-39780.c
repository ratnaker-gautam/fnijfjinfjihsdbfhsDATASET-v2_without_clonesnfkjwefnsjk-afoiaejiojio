//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_PRIME_COUNT 100000

int main() {
    // Initialize the prime numbers array.
    uint32_t primes[MAX_PRIME_COUNT];

    // Initialize the first prime number.
    primes[0] = 2;

    // Initialize the prime count.
    uint32_t prime_count = 1;

    // Initialize the iterator.
    uint32_t i;

    // Iterate over the numbers from 3 to the maximum prime count.
    for (i = 3; i <= MAX_PRIME_COUNT; i += 2) {
        // Initialize the is_prime flag.
        int is_prime = 1;

        // Iterate over the primes array.
        uint32_t j;
        for (j = 0; j < prime_count; j++) {
            // Check if the number is divisible by any of the primes.
            if (i % primes[j] == 0) {
                // The number is not prime.
                is_prime = 0;

                // Break out of the inner loop.
                break;
            }
        }

        // If the number is prime, add it to the primes array.
        if (is_prime) {
            primes[prime_count] = i;

            // Increment the prime count.
            prime_count++;
        }
    }

    // Print the prime numbers.
    for (i = 0; i < prime_count; i++) {
        printf("%u\n", primes[i]);
    }

    return 0;
}