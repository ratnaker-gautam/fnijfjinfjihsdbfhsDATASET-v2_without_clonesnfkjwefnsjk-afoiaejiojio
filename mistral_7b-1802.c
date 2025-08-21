//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: irregular
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return false;
    }
    return true;
}

// Function to generate prime numbers using sieve of Eratosthenes method
void sieve_of_eratosthenes(int limit, int primes[]) {
    bool is_composite[limit + 1];
    memset(is_composite, 0, sizeof(is_composite));

    for (int p = 2; p * p <= limit; p++) {
        if (!is_composite[p]) {
            for (int i = p * p; i <= limit; i += p) {
                is_composite[i] = true;
            }
        }
    }

    int prime_index = 0;
    for (int i = 2; i <= limit; i++) {
        if (!is_composite[i]) {
            primes[prime_index++] = i;
        }
    }
}

int main() {
    srand(time(NULL));

    int limit = 100;
    int primes[limit];

    printf("Generating prime numbers using Sieve of Eratosthenes method...\n");
    clock_t start = clock();
    sieve_of_eratosthenes(limit, primes);
    clock_t end = clock();

    printf("Prime numbers up to %d:\n", limit);
    for (int i = 0; i < limit; i++) {
        if (is_prime(primes[i])) {
            printf("%d ", primes[i]);
        }
    }
    printf("\nTime taken: %fs\n", (float)(end - start) / CLOCKS_PER_SEC);

    // Let's add some irregularity, let's dance with numbers!
    printf("\nLet's dance with prime numbers!\n");
    int random_number = rand() % limit + 1;
    printf("Random prime number: %d\n", random_number);

    if (is_prime(random_number)) {
        printf("Yay! That's a prime number!\n");
        int factor = 2;
        while (random_number % 2 == 0) {
            random_number /= 2;
            printf("Factorized by 2: %d\n", random_number);
            random_number--;
        }

        for (int i = 3; i <= sqrt(random_number); i += 2) {
            while (random_number % i == 0) {
                random_number /= i;
                printf("Factorized by %d: %d\n", i, random_number);
                random_number--;
            }
        }

        if (random_number > 2) {
            printf("Last factor: %d\n", random_number);
        }
    } else {
        printf("Oops! That's not a prime number.\n");
    }

    return 0;
}