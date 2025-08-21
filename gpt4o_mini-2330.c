//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_LIMIT 10000

// Function to initialize the prime number array
void initialize_prime_array(bool *is_prime, int size) {
    for (int i = 0; i < size; i++) {
        is_prime[i] = true; // Assume all numbers are prime initially
    }
    is_prime[0] = false; // 0 is not a prime number
    is_prime[1] = false; // 1 is not a prime number
}

// Function to generate prime numbers up to a maximum limit using the Sieve of Eratosthenes
void generate_primes(bool *is_prime, int max_limit) {
    for (int i = 2; i <= sqrt(max_limit); i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= max_limit; j += i) {
                is_prime[j] = false; // Mark multiples of i as non-prime
            }
        }
    }
}

// Function to display the generated prime numbers
void display_primes(bool *is_prime, int max_limit) {
    printf("** Prime Numbers Up to %d **\n", max_limit);
    for (int i = 2; i <= max_limit; i++) {
        if (is_prime[i]) {
            printf("%d ", i);
            if ((i % 10) == 0) {
                printf("\n"); // New line after every 10 primes
            }
        }
    }
    printf("\n** End of Prime Numbers **\n");
}

// Function to interactively get the maximum limit from the user
int get_max_limit() {
    int limit;
    printf("Enter the maximum number up to which to generate prime numbers (max %d): ", MAX_LIMIT);
    scanf("%d", &limit);
    
    // Validate the input
    while (limit < 2 || limit > MAX_LIMIT) {
        printf("Invalid input! Please enter a number between 2 and %d: ", MAX_LIMIT);
        scanf("%d", &limit);
    }
    
    return limit;
}

// Main function to execute the futuristic prime generator
int main() {
    printf("***** Futuristic Prime Number Generator *****\n");
    printf("Initializing the cosmic prime generation engine...\n");
    
    // Memory allocation for prime number tracking
    bool *is_prime = malloc((MAX_LIMIT + 1) * sizeof(bool));
    if (is_prime == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    // Initialize the prime number array and generate primes
    initialize_prime_array(is_prime, MAX_LIMIT);
    int max_limit = get_max_limit();
    printf("Engaging primary calculations...\n");
    generate_primes(is_prime, max_limit);
    
    // Displaying the generated primes
    display_primes(is_prime, max_limit);
    
    // Cleanup and freeing allocated memory
    free(is_prime);
    printf("Resource cleanup complete. Prime generation process concluded!\n");
    return 0;
}