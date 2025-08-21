//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LIMIT 10000 // Define the maximum limit for prime generation

// Function to check if a number is prime
int is_prime(int number) {
    if (number <= 1) {
        return 0; // 0 and 1 are not prime numbers
    }
    if (number <= 3) {
        return 1; // 2 and 3 are prime numbers
    }
    if (number % 2 == 0 || number % 3 == 0) {
        return 0; // Eliminate multiples of 2 and 3
    }
    for (int i = 5; i * i <= number; i += 6) {
        if (number % i == 0 || number % (i + 2) == 0) {
            return 0; // Eliminate multiples of all other primes
        }
    }
    return 1; // The number is prime
}

// Function to generate prime numbers up to a specified limit
void generate_primes(int limit) {
    printf("Prime numbers up to %d are:\n", limit);
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

// Function to calculate the number of primes found
int count_primes(int limit) {
    int count = 0;
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            count++;
        }
    }
    return count;
}

// Function to generate a list of prime numbers and store them in an array
void store_primes(int limit, int *prime_array, int *size) {
    *size = 0; // Initialize size to zero
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            prime_array[(*size)++] = i; // Store prime and increment size
        }
    }
}

// Function to print the stored prime numbers
void print_stored_primes(int *prime_array, int size) {
    printf("Stored prime numbers are:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", prime_array[i]);
    }
    printf("\n");
}

int main() {
    int limit = MAX_LIMIT;
    int *prime_array = (int *)malloc(limit * sizeof(int)); // Dynamic memory allocation
    if (prime_array == NULL) {
        printf("Memory allocation failed!\n");
        return 1; // Exit if memory allocation fails
    }

    // Generate and display prime numbers
    generate_primes(limit);
    int size;
    store_primes(limit, prime_array, &size);
    
    // Print the total number of primes found
    printf("Total prime numbers found: %d\n", size);
    
    // Print stored prime numbers
    print_stored_primes(prime_array, size);

    free(prime_array); // Free dynamically allocated memory
    return 0; // Return success
}