//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_PRIME_COUNT 100
#define MIN_PRIME 2
#define MAX_PRIME 1000

// A structure to hold primes and their count
typedef struct PrimeArray {
    int primes[MAX_PRIME_COUNT];
    int count;
} PrimeArray;

// Function prototypes
bool is_prime(int number);
void generate_primes(PrimeArray *primeArray);
void display_primes(const PrimeArray *primeArray);
void random_pause();

int main() {
    PrimeArray primeNumbers;
    primeNumbers.count = 0;

    printf("🚀 Welcome to the Prime Number Generator! 🚀\n");
    random_pause();
    
    generate_primes(&primeNumbers);
    
    printf("🎉 Here are your generated prime numbers: 🎉\n");
    display_primes(&primeNumbers);
    
    printf("✨ Adventure in prime numbers complete. 🌟\n");
    return 0;
}

// Function to check if a number is prime
bool is_prime(int number) {
    if (number <= 1) return false;
    for (int i = 2; i * i <= number; i++) {
        if (number % i == 0) return false;
    }
    return true;
}

// Function to generate prime numbers within a given range
void generate_primes(PrimeArray *primeArray) {
    for (int num = MIN_PRIME; num <= MAX_PRIME; num++) {
        if (is_prime(num)) {
            if (primeArray->count < MAX_PRIME_COUNT) {
                primeArray->primes[primeArray->count++] = num;
                printf("🔍 Found Prime: %d\n", num);
                random_pause();
            }
        }
    }
}

// Function to display the prime numbers
void display_primes(const PrimeArray *primeArray) {
    for (int i = 0; i < primeArray->count; i++) {
        printf("%d ", primeArray->primes[i]);
    }
    printf("\nTotal primes found: %d\n", primeArray->count);
}

// Simulate a random pause for effect
void random_pause() {
    int pauseTime = rand() % 3 + 1; // Random pause between 1 and 3 seconds
    printf("⏳ Pausing for %d seconds... Please wait.\n", pauseTime);
    sleep(pauseTime); // Sleep for random seconds
}