//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUM 10000000

int isPrime(int num) {
    if (num <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int primes[MAX_NUM];
    int numPrimes = 0;

    for (int i = 2; numPrimes < MAX_NUM; i++) {
        if (isPrime(i)) {
            primes[numPrimes++] = i;
        }
    }

    int n = 0;
    while (n <= 0 || n >= MAX_NUM) {
        printf("Enter a number between 1 and %d: ", MAX_NUM);
        scanf("%d", &n);
    }

    int count = 0;
    for (int i = 0; i < numPrimes; i++) {
        if (primes[i] == n) {
            printf("%d is a prime number.\n", n);
            count++;
        }
    }

    if (count == 0) {
        printf("%d is not a prime number.\n", n);
    }

    return 0;
}