//Code Llama-13B DATASET v1.0 Category: Prime Number Generator ; Style: Alan Turing
/*
 * Prime Number Generator
 *
 * A program that generates prime numbers using the Sieve of Eratosthenes algorithm
 *
 * Author: Alan Turing
 * Date: March 17, 1937
 */

#include <stdio.h>
#include <stdbool.h>

#define MAX_NUM 1000

// Function to check if a number is prime
bool is_prime(int num) {
    int i;
    for (i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to generate prime numbers
void generate_primes(int num) {
    int i, j;
    bool prime[MAX_NUM];

    // Initialize the prime array
    for (i = 0; i < MAX_NUM; i++) {
        prime[i] = true;
    }

    // Iterate through the array and mark non-primes as false
    for (i = 2; i <= num / 2; i++) {
        if (prime[i] == true) {
            for (j = i * i; j < MAX_NUM; j += i) {
                prime[j] = false;
            }
        }
    }

    // Print the prime numbers
    for (i = 2; i < MAX_NUM; i++) {
        if (prime[i] == true) {
            printf("%d\n", i);
        }
    }
}

int main() {
    generate_primes(1000);
    return 0;
}