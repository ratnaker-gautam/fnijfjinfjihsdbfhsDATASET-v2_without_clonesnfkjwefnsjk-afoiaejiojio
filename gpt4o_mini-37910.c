//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NUM 1000

// Function Prototypes
void display_intro();
void generate_primes(int max);
bool is_prime(int num);
void display_primes(int primes[], int count);

int main() {
    // Step 1: Display introductory message
    display_intro();
    
    // Step 2: Generate and display prime numbers up to MAX_NUM
    generate_primes(MAX_NUM);
    
    // Step 3: Exit the program with a friendly message
    printf("\nThank you for using the Retro Prime Number Generator!\n");
    printf("Press Enter to exit...");
    getchar();

    return 0;
}

// Function to display the introduction
void display_intro() {
    printf("*******************************************\n");
    printf("*        Retro Prime Number Generator     *\n");
    printf("*******************************************\n");
    printf("* Finding all prime numbers up to %d...   *\n", MAX_NUM);
    printf("*******************************************\n");
}

// Function to generate and display prime numbers up to a specified limit
void generate_primes(int max) {
    int primes[MAX_NUM];
    int count = 0;

    printf("Generating prime numbers...\n");

    for (int i = 2; i <= max; i++) {
        if (is_prime(i)) {
            primes[count++] = i; // Store the prime number
        }
    }

    // Step 4: Display the found prime numbers
    display_primes(primes, count);
}

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false; // 0 and 1 are not prime numbers
    if (num <= 3) return true; // 2 and 3 are prime numbers

    // Check for factors from 2 to the square root of num
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) {
            return false; // Found a factor, not prime
        }
    }

    return true; // No factors found, it is prime
}

// Function to display the prime numbers
void display_primes(int primes[], int count) {
    printf("Found %d prime numbers:\n", count);
    for (int i = 0; i < count; i++) {
        printf("%d ", primes[i]);
        if ((i + 1) % 10 == 0) { // Format output: new line after every 10 primes
            printf("\n");
        }
    }
    printf("\n");
}