//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_NUM 1000000
#define MAX_FACTOR 1000

int is_prime(int num) {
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

void sieve_of_eratosthenes(int num, int primes[]) {
    int count = 0, i, j;
    for (i = 2; i <= num; i++) {
        primes[i] = true;
    }
    for (i = 2; i <= sqrt(num); i++) {
        if (primes[i]) {
            for (j = i * i; j <= num; j += i) {
                primes[j] = false;
            }
        }
    }
    for (i = 2; i <= num; i++) {
        if (primes[i]) {
            primes[count++] = i;
        }
    }
}

int main() {
    srand(time(NULL));
    int num_primes = rand() % MAX_NUM + 1;
    int primes[MAX_NUM];
    int count = 0;

    while (count < num_primes) {
        int num = rand() % MAX_NUM + 1;
        if (is_prime(num)) {
            primes[count++] = num;
        }
    }

    printf("Generating %d prime numbers:\n", num_primes);
    for (int i = 0; i < num_primes; i++) {
        printf("%d ", primes[i]);
    }

    return 0;
}