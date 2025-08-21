//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LIMIT 100

void findPrimes(int n, int* primes) {
    int count = 0, isPrime;
    for (int i = 2; i <= n; i++) {
        isPrime = 1; // assume it's prime
        for (int j = 2; j <= sqrt(i); j++) {
            if (i % j == 0) {
                isPrime = 0; // found a divisor
                break;
            }
        }
        if (isPrime) {
            primes[count++] = i;
        }
    }
}

void findPerfectSquares(int n, int* squares) {
    int count = 0;
    for (int i = 1; i * i <= n; i++) {
        squares[count++] = i * i;
    }
}

void decodeMessage(int* primes, int primeCount, int* squares, int squareCount) {
    printf("Decoded message:\n");
    for (int i = 0; i < primeCount && i < squareCount; i++) {
        printf("Prime: %d, Perfect Square: %d, Combined: %d\n", primes[i], squares[i], primes[i] + squares[i]);
    }
}

int main() {
    int primes[MAX_LIMIT];
    int squares[MAX_LIMIT];
    int primeCount, squareCount;

    // Sherlock's math riddle begins! 
    printf("Sherlock Holmes is on a case involving prime numbers and perfect squares!\n\n");

    // Step 1: Find all prime numbers up to MAX_LIMIT
    printf("Finding prime numbers up to %d...\n", MAX_LIMIT);
    findPrimes(MAX_LIMIT, primes);
    
    // Count how many primes found
    for (primeCount = 0; primes[primeCount] != 0 && primeCount < MAX_LIMIT; primeCount++);

    // Step 2: Find all perfect squares up to MAX_LIMIT
    printf("Finding perfect squares up to %d...\n", MAX_LIMIT);
    findPerfectSquares(MAX_LIMIT, squares);
    
    // Count how many perfect squares found
    for (squareCount = 0; squares[squareCount] != 0 && squareCount < MAX_LIMIT; squareCount++);

    // Step 3: Decode the message using found primes and perfect squares
    decodeMessage(primes, primeCount, squares, squareCount);
    
    // Final note from Holmes to Watson
    printf("\nHolmes concludes that by analyzing the relationships between prime numbers and their corresponding perfect squares,\nwe can uncover deeper mysteries intertwined in the psyche of the criminal mind!\n");

    return 0;
}