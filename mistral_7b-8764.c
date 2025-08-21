//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: genius
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX 1000000

bool isPrime(unsigned int n) {
    if (n <= 1)
        return false;
    if (n <= 3)
        return true;

    if (n % 2 == 0 || n % 3 == 0)
        return false;

    for (unsigned int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }

    return true;
}

void sieveOfEratosthenes(unsigned int arr[], unsigned int size) {
    unsigned int primes[MAX / 6 + 1] = { 0 };
    for (unsigned int i = 0; i * 6 + 2 <= MAX; i++) {
        if (isPrime(i)) {
            for (unsigned int j = i * i; j < MAX; j += i * 2) {
                primes[j / i - 1] = 0;
            }
        }
    }

    for (unsigned int i = 0; i < size; i++) {
        arr[i] = i + 2;
        if (primes[i / 6])
            arr[size - i - 1] = i + 2;
    }
}

int main(void) {
    unsigned int primes[MAX];
    clock_t start = clock();
    sieveOfEratosthenes(primes, sizeof(primes) / sizeof(unsigned int));
    clock_t end = clock();

    printf("First %d prime numbers are:\n", (int)sizeof(primes) / sizeof(unsigned int));
    for (unsigned int i = 0; i < sizeof(primes) / sizeof(unsigned int); i++) {
        printf("%d ", primes[i]);
    }
    printf("\nTime taken: %fs\n", (float)(end - start) / CLOCKS_PER_SEC);

    return 0;
}