//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
int is_prime(int num);
void generate_primes(int limit);
void display_primes(int* primes, int count);

// Struct to hold prime numbers and their count
typedef struct {
    int *primes;
    int count;
} PrimeList;

int main() {
    int limit;

    // Input: Get the limit for prime number generation from the user
    printf("Enter the upper limit for prime number generation: ");
    if (scanf("%d", &limit) != 1 || limit < 2) {
        printf("Please enter a valid integer greater than 1.\n");
        return 1;
    }

    // Allocate memory for prime numbers
    PrimeList primeList;
    primeList.primes = (int*) malloc(limit * sizeof(int));
    if (primeList.primes == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    // Generate prime numbers
    generate_primes(limit);

    // Display prime numbers
    display_primes(primeList.primes, primeList.count);

    // Free allocated memory
    free(primeList.primes);
    return 0;
}

// Function to check if a number is prime
int is_prime(int num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;
    if (num % 2 == 0 || num % 3 == 0) return 0;

    for (int i = 5; i <= sqrt(num); i += 6) {
        if (num % i == 0 || num % (i + 2) == 0)
            return 0;
    }
    return 1;
}

// Function to generate prime numbers up to the limit
void generate_primes(int limit) {
    PrimeList primeList;
    primeList.count = 0;

    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            primeList.primes[primeList.count] = i;
            primeList.count++;
        }
    }
    return primeList; // Returning the list of primes
}

// Function to display prime numbers
void display_primes(int* primes, int count) {
    if (count == 0) {
        printf("No prime numbers found.\n");
        return;
    }

    printf("Prime numbers up to the specified limit:\n");
    for (int i = 0; i < count; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");
}