//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) {
        return false;
    }
    for (int i = 2; i <= num / 2; ++i) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to generate prime numbers up to a given limit
int* generate_primes(int limit) {
    int num_primes = 0;
    for (int i = 2; i <= limit; ++i) {
        if (is_prime(i)) {
            num_primes++;
        }
    }

    int* primes = malloc(sizeof(int) * num_primes);
    int index = 0;
    for (int i = 2; i <= limit; ++i) {
        if (is_prime(i)) {
            primes[index++] = i;
        }
    }

    return primes;
}

// Function to print an array of prime numbers
void print_primes(int* primes, int num_primes) {
    for (int i = 0; i < num_primes; ++i) {
        printf("%d ", primes[i]);
    }
    printf("\n");
}

int main() {
    int limit = 100;
    int* primes = generate_primes(limit);
    print_primes(primes, limit);
    free(primes);
    return 0;
}