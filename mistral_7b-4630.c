//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX 1000000

bool is_prime[MAX + 1];

void sieve_of_eratosthenes() {
    memset(is_prime, true, sizeof(is_prime));
    is_prime[0] = is_prime[1] = false;

    for (int p = 2; p * p <= MAX; p++) {
        if (is_prime[p]) {
            for (int i = p * p; i <= MAX; i += p)
                is_prime[i] = false;
        }
    }
}

void print_primes(int limit) {
    if (is_prime[limit]) {
        printf("%d ", limit);
    }
    for (int i = limit - 1; i >= 2; i--) {
        if (is_prime[i] && limit % i == 0) {
            printf("%d ", i);
            limit /= i;
            break;
        }
    }
}

int main() {
    int n, limit;

    printf("Enter the number of prime numbers you want to generate: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input! Please enter a positive integer.\n");
        return 1;
    }

    sieve_of_eratosthenes();

    printf("The first %d prime numbers are:\n", n);
    limit = 0;

    while (n > 0) {
        print_primes(limit);
        limit += 2; // Consider only even numbers to skip odd numbers that are already generated
        n--;
    }

    printf("\n");

    return 0;
}