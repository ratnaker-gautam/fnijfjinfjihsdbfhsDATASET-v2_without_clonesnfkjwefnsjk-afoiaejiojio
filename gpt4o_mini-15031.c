//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void displayIntroduction() {
    printf("Welcome, dear reader, to a rather curious tale of numbers, mystery, and logic.\n");
    printf("In this script, we shall conjure the elusive prime numbers, those magnificent entities that \n");
    printf("remain only divisible by themselves and the unity. Just as I, Sherlock Holmes, deduce the \n");
    printf("truth hidden beneath the veil of deception, we shall unveil the primes!\n");
}

bool isPrime(int n) {
    if (n <= 1) {
        return false; // No primes less than 2
    }
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return false; // n is divisible by i, hence not prime
        }
    }
    return true; // If no divisors found, n is prime
}

void generatePrimes(int limit) {
    printf("The prime numbers up to %d are as follows:\n", limit);
    for (int i = 2; i <= limit; i++) {
        if (isPrime(i)) {
            printf("%d ", i); // Print the prime number if found
        }
    }
    printf("\nThese numbers are truly special, each one a fortress of its own!\n");
}

void acquireLimit() {
    char input[100];
    int limit;

    printf("Pray, what limit shall we impose on our inquiry of primes? ");
    fgets(input, sizeof(input), stdin); // Safely read input

    // Convert input string to integer
    limit = atoi(input);
    if (limit <= 0) {
        printf("Only positive integers shall suffice! We cannot certainly pursue a negative limit.\n");
    } else {
        generatePrimes(limit); // Proceed to generate primes if limit is valid
    }
}

int main() {
    displayIntroduction();
    acquireLimit();
    
    printf("This has been a most enlightening endeavor, dear reader. Until we meet again in the realm of numbers!\n");
    return 0;
}