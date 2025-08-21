//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Alan Turing
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX 1000000

bool isPrime(int n) {
    if (n <= 1)
        return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0)
            return false;
    return true;
}

void SieveOfEratosthenes(int n) {
    int primes[n + 1];
    memset(primes, true, sizeof(primes));
    primes[0] = false;
    primes[1] = false;

    for (int p = 2; p * p <= n; p++) {
        if (primes[p]) {
            for (int i = p * p; i <= n; i += p)
                primes[i] = false;
        }
    }

    for (int p = 2; p <= n; p++) {
        if (primes[p])
            printf("%d ", p);
    }
}

int main() {
    int n;
    printf("Enter the value of n: ");
    scanf("%d", &n);

    if (n > MAX) {
        printf("n should be less than or equal to %d", MAX);
        return 0;
    }

    int count = 0;
    int num;

    for (int i = 2; count < n; i++) {
        if (isPrime(i)) {
            printf("%d ", i);
            count++;
        }
    }

    return 0;
}