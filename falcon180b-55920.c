//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 10000

int isPrime(int n);
void sieveOfEratosthenes(int limit);
void generatePrimes();

int main() {
    srand(time(NULL));
    sieveOfEratosthenes(MAX_NUM);
    generatePrimes();
    return 0;
}

int isPrime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

void sieveOfEratosthenes(int limit) {
    int primes[MAX_PRIMES];
    int numPrimes = 0;
    for (int i = 2; numPrimes < MAX_PRIMES; i++) {
        if (isPrime(i)) {
            primes[numPrimes++] = i;
        }
    }
    printf("Found %d primes up to %d\n", numPrimes, limit);
}

void generatePrimes() {
    int numPrimes = 0;
    int primes[MAX_PRIMES];
    memset(primes, 0, sizeof(primes));
    for (int i = 2; numPrimes < MAX_PRIMES; i++) {
        if (isPrime(i)) {
            primes[numPrimes++] = i;
        }
    }
    printf("Generating %d primes...\n", numPrimes);
    for (int i = 0; i < numPrimes; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");
}