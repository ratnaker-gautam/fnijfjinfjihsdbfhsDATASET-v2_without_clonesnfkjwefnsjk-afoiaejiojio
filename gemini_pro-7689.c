//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) {
        return false;
    }
    for (int i = 2; i <= num / 2; ++i) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to generate prime numbers up to a given limit
void generatePrimes(int limit) {
    printf("Prime numbers up to %d:\n", limit);
    for (int i = 2; i <= limit; ++i) {
        if (isPrime(i)) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

// Function to find the nth prime number
int findNthPrime(int n) {
    int count = 0;
    int num = 2;
    while (count < n) {
        if (isPrime(num)) {
            count++;
        }
        num++;
    }
    return num - 1;
}

// Function to test the prime number generator
void testPrimes() {
    printf("Testing prime number generator:\n");
    printf("Is 7 prime? %s\n", isPrime(7) ? "Yes" : "No");
    printf("Is 10 prime? %s\n", isPrime(10) ? "Yes" : "No");
    printf("The 10th prime number is: %d\n", findNthPrime(10));
    generatePrimes(100);
}

int main() {
    testPrimes();
    return 0;
}