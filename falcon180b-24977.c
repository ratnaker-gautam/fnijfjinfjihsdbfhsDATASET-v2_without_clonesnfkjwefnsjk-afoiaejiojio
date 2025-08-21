//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX 1000000000
#define NUM_PRIMES 100

// Function to determine if a number is prime
int isPrime(int num) {
    int i = 2;
    while (i <= sqrt(num)) {
        if (num % i == 0) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to generate a list of prime numbers
void generatePrimes(int numPrimes, int *primes) {
    int i = 2;
    while (numPrimes > 0) {
        if (isPrime(i)) {
            primes[numPrimes - 1] = i;
            numPrimes--;
        }
        i++;
    }
}

// Function to print a list of prime numbers
void printPrimes(int numPrimes, int *primes) {
    printf("Prime numbers:\n");
    for (int i = 0; i < numPrimes; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");
}

// Function to generate a random seed for the random number generator
int getSeed() {
    time_t now = time(NULL);
    return now % MAX;
}

// Function to generate a random prime number
int generateRandomPrime() {
    int seed = getSeed();
    srand(seed);
    int num = rand() % MAX;
    while (!isPrime(num)) {
        num = rand() % MAX;
    }
    return num;
}

// Main function
int main() {
    int numPrimes = NUM_PRIMES;
    int primes[NUM_PRIMES];
    generatePrimes(numPrimes, primes);
    printf("Generated %d prime numbers:\n", numPrimes);
    printPrimes(numPrimes, primes);
    int randomPrime = generateRandomPrime();
    printf("Random prime number: %d\n", randomPrime);
    return 0;
}