//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: safe
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define MAX_NUM 1000000000
#define MAX_PRIME 100000

bool isPrime(int num);
int getNextPrime(int currPrime);

int main() {
    int numPrimes = 0;
    int currPrime = 2;
    int nextPrime;

    printf("Generating prime numbers...\n");

    while (numPrimes < MAX_PRIME) {
        if (isPrime(currPrime)) {
            printf("%d\n", currPrime);
            numPrimes++;
        }
        currPrime = getNextPrime(currPrime);
    }

    printf("Generated %d prime numbers.\n", numPrimes);

    return 0;
}

bool isPrime(int num) {
    if (num <= 1) {
        return false;
    }

    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return false;
        }
    }

    return true;
}

int getNextPrime(int currPrime) {
    currPrime++;

    while (!isPrime(currPrime)) {
        currPrime++;
    }

    return currPrime;
}