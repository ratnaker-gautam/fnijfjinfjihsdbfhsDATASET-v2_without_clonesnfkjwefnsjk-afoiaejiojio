//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUMBERS 100000
#define MAX_ATTEMPTS 1000

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to generate a random prime number
int generate_prime() {
    int n;
    do {
        n = rand() % (MAX_NUMBERS - 2) + 2;
    } while (!is_prime(n));
    return n;
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time
    int primes[MAX_NUMBERS];
    int count = 0;

    // Generate the first prime number
    int first_prime = generate_prime();
    primes[count++] = first_prime;

    // Generate the remaining prime numbers
    while (count < MAX_NUMBERS && count < MAX_ATTEMPTS) {
        int new_prime = generate_prime();
        if (new_prime > first_prime) {
            primes[count++] = new_prime;
            first_prime = new_prime;
        }
    }

    // Print the list of prime numbers
    printf("Prime numbers:\n");
    for (int i = 0; i < count; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");

    return 0;
}