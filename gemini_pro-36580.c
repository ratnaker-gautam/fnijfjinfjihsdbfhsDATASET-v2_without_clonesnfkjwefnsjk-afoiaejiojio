//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: peaceful
#include <stdio.h>
#include <stdbool.h>

// Define the maximum number of primes to generate
#define MAX_PRIMES 1000

// Create an array to store the prime numbers
int primes[MAX_PRIMES];

// Function to check if a number is prime
bool is_prime(int n) {
    if (n <= 1) {
        return false;
    } else if (n <= 3) {
        return true;
    } else if (n % 2 == 0 || n % 3 == 0) {
        return false;
    }

    int i;
    for (i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }

    return true;
}

// Function to generate the prime numbers
void generate_primes() {
    int i, count = 0;

    for (i = 2; count < MAX_PRIMES; i++) {
        if (is_prime(i)) {
            primes[count++] = i;
        }
    }
}

// Function to print the prime numbers
void print_primes() {
    int i;

    for (i = 0; i < MAX_PRIMES; i++) {
        printf("%d ", primes[i]);
    }
}

int main() {
    // Generate the prime numbers
    generate_primes();

    // Print the prime numbers
    print_primes();

    return 0;
}