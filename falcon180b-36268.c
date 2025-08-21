//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 1000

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

int main() {
    srand(time(NULL));

    int primes[MAX_PRIMES];
    int numPrimes = 0;

    for (int i = 2; numPrimes < MAX_PRIMES; i++) {
        if (isPrime(i)) {
            primes[numPrimes++] = i;
        }
    }

    int nums[MAX_NUM];
    int numNums = 0;

    for (int i = 0; numNums < MAX_NUM; i++) {
        if (rand() % 2 == 0) {
            nums[numNums++] = primes[rand() % MAX_PRIMES];
        } else {
            nums[numNums++] = rand() % MAX_NUM;
        }
    }

    printf("Prime numbers between 2 and %d:\n", MAX_NUM);
    for (int i = 0; i < numNums; i++) {
        printf("%d ", nums[i]);
    }

    return 0;
}