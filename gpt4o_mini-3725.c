//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_LIMIT 1000

// Function to check if a number is prime
bool is_prime(int n) {
    if (n <= 1) {
        return false;
    }
    if (n <= 3) {
        return true;
    }
    if (n % 2 == 0 || n % 3 == 0) {
        return false;
    }

    for (int i = 5; i <= sqrt(n); i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

// Function to print prime numbers up to a given limit
void print_primes(int limit) {
    printf("🌌 Prime Numbers Up To %d 🌌\n", limit);
    printf("====================================\n");
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            printf("✨ %d\n", i);
        }
    }
    printf("====================================\n");
}

// Function to generate a random limit for prime generation
int random_limit() {
    return rand() % MAX_LIMIT + 1; // Random limit between 1 and MAX_LIMIT
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL)); 

    // Generates a random limit for prime generation
    int limit = random_limit();
    printf("🎨 Random Limit Generated: %d 🎨\n", limit);

    // Print the prime numbers up to the random limit
    print_primes(limit);

    return 0;
}