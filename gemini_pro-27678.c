//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Function to generate a random number between min and max
int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to check if a number is prime
bool is_prime(int n) {
    if (n <= 1) {
        return false;
    }
    for (int i = 2; i < n; i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to generate a prime number
int generate_prime_number() {
    int n;
    do {
        n = generate_random_number(1, 1000);
    } while (!is_prime(n));
    return n;
}

// Function to print a prime number
void print_prime_number(int n) {
    printf("%d\n", n);
}

// Function to generate and print a list of prime numbers
void generate_and_print_prime_numbers(int n) {
    for (int i = 0; i < n; i++) {
        print_prime_number(generate_prime_number());
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate and print a list of 10 prime numbers
    generate_and_print_prime_numbers(10);

    return 0;
}