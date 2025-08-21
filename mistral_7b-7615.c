//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define BUFFER_SIZE 10000
#define MIN_PRIME 10
#define MAX_PRIME 50
#define SEED 131452
typedef struct {
    int prime;
    int count;
} prime_stats;
prime_stats primes[MAX_PRIME];
void sieve_of_eratosthenes(int limit) {
    int sieve[limit + 1];
    int i, j;
    for (i = 0; i <= limit; i++) {
        sieve[i] = 1;
    }
    sieve[0] = sieve[1] = 0;
    for (i = 2; i <= limit; i++) {
        if (sieve[i] == 1) {
            for (j = i * i; j <= limit; j += i) {
                sieve[j] = 0;
            }
        }
    }
    for (i = MIN_PRIME, j = 0; i <= MAX_PRIME; i++) {
        if (sieve[i] == 1) {
            primes[j].prime = i;
            primes[j++].count = 0;
        }
    }
}
int is_prime(int num) {
    int i;
    for (i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}
int generate_prime() {
    static int prime = MIN_PRIME;
    while (!is_prime(prime)) {
        prime++;
    }
    primes[primes[MAX_PRIME - 1].count].prime = prime;
    primes[primes[MAX_PRIME - 1].count++].count++;
    return prime;
}
int main() {
    int i, j;
    srand(SEED);
    sieve_of_eratosthenes(100000);
    int array[BUFFER_SIZE];
    int size = 0;
    clock_t start = clock();
    for (i = 0; size < BUFFER_SIZE; i++) {
        array[i] = generate_prime();
        size++;
    }
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Generated %d prime numbers in %.12fs\n", size, time_taken);
    for (i = 0; i < MAX_PRIME; i++) {
        printf("\nPrime Number %d Occurrences: %d", primes[i].prime, primes[i].count);
    }
    return 0;
}