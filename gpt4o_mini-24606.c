//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_SIZE 1000

// Function to check if a number is prime
bool is_prime(int number) {
    if (number <= 1) {
        return false; // 0 and 1 are not prime numbers
    }
    if (number <= 3) {
        return true; // 2 and 3 are prime numbers
    }
    if (number % 2 == 0 || number % 3 == 0) {
        return false; // Multiple of 2 or 3
    }
    for (int i = 5; i * i <= number; i += 6) {
        if (number % i == 0 || number % (i + 2) == 0) {
            return false; // Found a factor
        }
    }
    return true; // Prime number found
}

// Function to generate prime numbers up to a specified limit
void generate_primes(int limit, int *primes, int *prime_count) {
    *prime_count = 0;
    for (int num = 2; num <= limit; num++) {
        if (is_prime(num)) {
            primes[(*prime_count)++] = num; // Store prime number
        }
    }
}

// Function to print the generated prime numbers
void print_primes(int *primes, int prime_count) {
    if (prime_count == 0) {
        printf("No prime numbers found.\n");
        return;
    }

    printf("Generated Prime Numbers:\n");
    for (int i = 0; i < prime_count; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");
}

// Function to handle user input and ensure validity
int get_user_input() {
    int limit;
    char input[20];

    while (true) {
        printf("Enter the upper limit for generating prime numbers (positive integer): ");
        fgets(input, sizeof(input), stdin);
        limit = atoi(input);

        if (limit > 0) {
            break; // Valid input
        }
        printf("Invalid input. Please enter a positive integer.\n");
    }
    return limit;
}

// Main function
int main() {
    int upper_limit;
    int primes[MAX_SIZE];
    int prime_count;

    upper_limit = get_user_input(); // Get user input for the limit
    generate_primes(upper_limit, primes, &prime_count); // Generate primes
    print_primes(primes, prime_count); // Print the prime numbers

    return 0; // Successful exit
}