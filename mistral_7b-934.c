//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: imaginative
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>

#define MAX 1000000

bool is_prime[MAX + 1];

void sieve_of_eratosthenes() {
    int i, j, limit;
    memset(is_prime, true, sizeof(is_prime));

    is_prime[0] = is_prime[1] = false;

    limit = sqrt(MAX);
    for (i = 2; i <= limit; ++i) {
        if (is_prime[i]) {
            for (j = i * i; j <= MAX; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

void print_primes(int limit) {
    int i = 2;
    printf("Primes up to %d:\n", limit);
    while (i * i <= limit) {
        if (is_prime[i]) {
            printf("%d ", i);
            int j = i;
            while (j <= limit) {
                if (is_prime[j]) {
                    printf("%d ", j);
                }
                j += i;
            }
            printf("\n");
        }
        ++i;
    }
}

int main() {
    int seed;
    clock_t start;

    printf("Enter a seed for random number generator: ");
    scanf("%d", &seed);
    srand(seed);

    start = clock();
    sieve_of_eratosthenes();
    print_primes(MAX);
    printf("\nGenerating a magical prime number...\n");

    int prime, power;
    do {
        prime = rand() % MAX + 1;
        power = 1 + rand() % 10;
    } while (!is_prime[prime] || power > 10);

    printf("A magical prime number raised to the power of %d is:\n", power);
    printf("%lld\n", (long long) pow((long double) prime, (long double) power));

    clock_t end = clock();
    printf("\nElapsed time: %f seconds\n", (float) (end - start) / CLOCKS_PER_SEC);

    return 0;
}