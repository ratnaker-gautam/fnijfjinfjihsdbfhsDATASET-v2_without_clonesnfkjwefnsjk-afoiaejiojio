//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void printLine(int n) {
    for(int i = 0; i < n; i++) {
        printf("=");
    }
    printf("\n");
}

void generatePrimes(int limit) {
    int *sieve = (int *)malloc((limit + 1) * sizeof(int));
    memset(sieve, 1, (limit + 1) * sizeof(int)); // Initialize all numbers as prime
    sieve[0] = sieve[1] = 0; // 0 and 1 are not primes

    int sqrtLimit = sqrt(limit);

    for(int i = 2; i <= sqrtLimit; i++) {
        if(sieve[i]) {
            for(int j = i * i; j <= limit; j += i) {
                sieve[j] = 0; // Mark non-prime numbers
            }
        }
    }

    printf("Prime numbers up to %d:\n", limit);
    for(int i = 2; i <= limit; i++) {
        if(sieve[i]) {
            printf("%d ", i);
        }
    }
    printf("\n");
    free(sieve);
}

int main() {
    printLine(50);
    printf("       Welcome to the Prime Number Generator       \n");
    printLine(50);

    int limit;
    
    while (1) {
        printf("Enter a positive integer limit for prime generation: ");
        
        if (scanf("%d", &limit) != 1 || limit < 2) {
            printf("Invalid input! Please enter a positive integer greater than 1.\n");
            while (getchar() != '\n'); // Clear the input buffer
            continue;
        }

        printLine(50);
        generatePrimes(limit);
        printLine(50);
        
        printf("Would you like to generate primes for another limit? (y/n): ");
        char response;
        while (getchar() != '\n'); // Clear the input buffer before reading a char
        scanf("%c", &response);
        
        if (response != 'y' && response != 'Y') {
            printf("Thank you for using the Prime Number Generator. Goodbye!\n");
            break;
        }
        printf("\n");
    }

    return 0;
}