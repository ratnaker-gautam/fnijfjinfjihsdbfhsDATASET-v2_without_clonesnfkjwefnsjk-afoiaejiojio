//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 10000000
#define MAX_PRIMES 10000
#define TRUE 1
#define FALSE 0

int isPrime(int num);
void generatePrimes(int *primes, int num);

int main() {
    int primes[MAX_PRIMES];
    int numPrimes = 0;
    srand(time(NULL));

    printf("Generating %d prime numbers...\n", MAX_PRIMES);
    for (int i = 2; numPrimes < MAX_PRIMES; i++) {
        if (isPrime(i)) {
            primes[numPrimes++] = i;
        }
    }

    printf("Prime numbers generated:\n");
    for (int i = 0; i < numPrimes; i++) {
        printf("%d ", primes[i]);
    }

    return 0;
}

int isPrime(int num) {
    if (num <= 1) {
        return FALSE;
    }

    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return FALSE;
        }
    }

    return TRUE;
}

void generatePrimes(int *primes, int num) {
    for (int i = 2; num > 0; i++) {
        if (isPrime(i)) {
            primes[num - 1] = i;
            num--;
        }
    }
}