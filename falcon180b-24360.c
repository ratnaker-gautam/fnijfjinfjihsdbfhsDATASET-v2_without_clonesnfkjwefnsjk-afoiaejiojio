//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_PRIMES 10000
#define FALSE 0
#define TRUE 1

int isPrime(int n);
void generatePrimes(int numbers[]);

int main() {
    int numbers[MAX_NUMBERS];
    int primes[MAX_PRIMES];
    int numPrimes = 0;
    int i, j;

    srand(time(NULL));

    // Fill the array with random integers between 2 and MAX_NUMBERS
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % MAX_NUMBERS + 2;
    }

    // Generate the prime numbers
    generatePrimes(numbers);

    // Print the prime numbers
    for (i = 0; i < numPrimes; i++) {
        printf("%d ", primes[i]);
    }

    return 0;
}

int isPrime(int n) {
    int i;

    if (n <= 1) {
        return FALSE;
    }

    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return FALSE;
        }
    }

    return TRUE;
}

void generatePrimes(int numbers[]) {
    int i, j;
    int primes[MAX_PRIMES];
    int numPrimes = 0;

    for (i = 0; i < MAX_NUMBERS; i++) {
        if (isPrime(numbers[i])) {
            primes[numPrimes++] = numbers[i];
        }
    }
}