//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PRIME 1000

void display_primes(int *primes, int count);
int is_prime(int number);
void generate_primes(int *primes, int max);

int main() {
    int *primes = (int *)malloc(MAX_PRIME * sizeof(int));
    if (primes == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    generate_primes(primes, MAX_PRIME);
    display_primes(primes, MAX_PRIME);

    free(primes);
    return EXIT_SUCCESS;
}

/* Function to display the generated prime numbers */
void display_primes(int *primes, int count) {
    printf("Prime numbers up to %d:\n", count);
    for (int i = 0; i < count; i++) {
        if (primes[i] != 0) { // Only display non-zero prime numbers
            printf("%d ", primes[i]);
        }
    }
    printf("\n");
}

/* Function to check if a number is prime */
int is_prime(int number) {
    if (number <= 1) return 0; // 0 and 1 are not prime numbers
    if (number == 2) return 1; // 2 is the only even prime number
    if (number % 2 == 0) return 0; // Exclude other even numbers

    for (int i = 3; i <= sqrt(number); i += 2) {
        if (number % i == 0) {
            return 0; // Number is divisible, thus not prime
        }
    }
    return 1; // Number is prime
}

/* Function to generate prime numbers up to a specified maximum */
void generate_primes(int *primes, int max) {
    int count = 0;

    for (int i = 2; i < max; i++) {
        if (is_prime(i)) {
            primes[count] = i;
            count++;
        }
    }
}