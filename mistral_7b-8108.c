//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BUF_SIZE 100000
#define N 311
#define M 3141592653589793238462643383279502884197169399375105820974944592307816406227022019561617371780402489122771312566261311084600032111111
#define A 1
#define B 2
#define C 2
#define D 1
#define SEED 13141592653589793238462643383279502884197169399375105820974944592307816406227022019561617371780402489122771312566261311084600032111111

unsigned long long int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

bool is_prime(unsigned long long int n) {
    if (n <= 1) {
        return false;
    }
    unsigned long long int i;
    for (i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    unsigned char buffer[BUF_SIZE];
    unsigned long long int primes[N];
    int prime_count = 0;
    unsigned long long int i, j, sum;

    srand(SEED);
    for (i = 0; i < BUF_SIZE; ++i) {
        buffer[i] = (unsigned char) rand();
    }

    for (i = 0; prime_count < N; ++i) {
        j = fibonacci(i);
        if (is_prime(j)) {
            primes[prime_count++] = j;
        }
    }

    printf("First %d prime numbers:\n", N);
    for (i = 0; i < N; ++i) {
        printf("%llu ", primes[i]);
    }
    printf("\n");

    sum = 0;
    for (i = 0; i < N; ++i) {
        sum += primes[i];
    }

    printf("Sum of first %d prime numbers: %llu\n", N, sum);

    return 0;
}