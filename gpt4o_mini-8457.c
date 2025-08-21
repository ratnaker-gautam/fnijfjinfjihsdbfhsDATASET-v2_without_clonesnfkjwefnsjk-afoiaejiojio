//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NUM 10000 // Limit for prime number generation
#define ARRAY_SIZE 1000 // Temporary array size for prime numbers

// Function prototypes
void generatePrimes(int n, int primes[], int *count);
bool isPrime(int num);
void printPrimes(int primes[], int count);

// Main function execution
int main() {
    int primes[ARRAY_SIZE]; // Array to hold the prime numbers
    int count = 0; // Count of found primes

    printf("Welcome to the Prime Number Generator!\n");
    printf("------------------------------------------------\n");
    printf("Generating all prime numbers from 2 to %d...\n", MAX_NUM);
   
    generatePrimes(MAX_NUM, primes, &count); // Generate prime numbers

    printf("Found %d prime numbers:\n", count);
    printPrimes(primes, count); // Print the found prime numbers

    return 0; // Successful execution
}

// Function to generate prime numbers
void generatePrimes(int n, int primes[], int *count) {
    for (int i = 2; i <= n; i++) {
        if (isPrime(i)) {
            if (*count < ARRAY_SIZE) {
                primes[*count] = i; // Store prime number
                (*count)++; // Increment the count
            } else {
                printf("Reached max array size. Stop storing primes.\n");
                break;
            }
        }
    }
}

// Function to check if a number is prime
bool isPrime(int num) {
    if (num < 2) return false; // Numbers less than 2 are not prime
    for (int i = 2; i * i <= num; i++) { // Check divisibility
        if (num % i == 0) {
            return false; // Not prime if divisible by any number
        }
    }
    return true; // Number is prime
}

// Function to print prime numbers
void printPrimes(int primes[], int count) {
    int numberPerLine = 10; // Limit for numbers printed per line
    for (int i = 0; i < count; i++) {
        printf("%-5d ", primes[i]); // Print each prime number
        if ((i + 1) % numberPerLine == 0) {
            printf("\n"); // New line after a set number of primes
        }
    }
    if (count % numberPerLine != 0) {
        printf("\n"); // Final newline if there are remaining primes
    }
}

// Function to calculate and report prime statistics
void reportStatistics(int count) {
    printf("Reported Statistics:\n");
    if (count > 0) {
        printf("Total Prime Numbers Found: %d\n", count);
        printf("Maximum Prime Number Generated: %d\n", MAX_NUM);
        printf("Average Value of Generated Primes: %.2f\n", (double)(MAX_NUM/2)); // Rough estimate
    } else {
        printf("No Prime Numbers Found!\n");
    }
}