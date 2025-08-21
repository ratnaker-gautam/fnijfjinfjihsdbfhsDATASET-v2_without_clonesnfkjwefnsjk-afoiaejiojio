//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to check if a number is prime
int isPrime(int n) {
    // If n is 1, it is not prime
    if (n == 1) {
        return 0;
    }

    // Iterate through all numbers from 2 to the square root of n
    for (int i = 2; i <= n / 2; ++i) {
        // If n is divisible by any number from 2 to its square root, it is not prime
        if (n % i == 0) {
            return 0;
        }
    }

    // If n is divisible by no number from 2 to its square root, it is prime
    return 1;
}

// Function to generate a random number between min and max
int getRandomNumber(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to generate a prime number between min and max
int generatePrimeNumber(int min, int max) {
    // Generate a random number between min and max
    int n = getRandomNumber(min, max);

    // Check if the number is prime
    while (!isPrime(n)) {
        // If the number is not prime, generate a new random number
        n = getRandomNumber(min, max);
    }

    // Return the prime number
    return n;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random prime number between 1 and 100
    int primeNumber = generatePrimeNumber(1, 100);

    // Print the prime number
    printf("The prime number is: %d\n", primeNumber);

    return 0;
}