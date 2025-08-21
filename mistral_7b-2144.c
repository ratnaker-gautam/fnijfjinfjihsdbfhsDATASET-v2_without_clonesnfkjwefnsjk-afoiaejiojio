//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: invasive
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 101

typedef struct {
    bool isPrime;
    char symbol;
} sieve_t;

void sieve_init(sieve_t *sieve) {
    for (size_t i = 0; i < SIZE; ++i) {
        sieve[i].isPrime = true;
        sieve[i].symbol = i + '0';
    }
    sieve[0].isPrime = false;
    sieve[1].isPrime = false;
}

void sieve_mark_composite(sieve_t *sieve, size_t index) {
    for (size_t i = index * index; i < SIZE; i += index) {
        sieve[i].isPrime = false;
    }
}

size_t next_prime(sieve_t *sieve, size_t current) {
    do {
        ++current;
    } while (!sieve[current].isPrime);
    return current;
}

void print_primes(sieve_t *sieve) {
    puts("Prime numbers between 1 and 100:");
    size_t index = 0;
    for (; index < 100; ++index) {
        if (sieve[index].isPrime) {
            printf("%c ", sieve[index].symbol);
        }
    }
    putchar('\n');
}

int main() {
    sieve_t sieve[SIZE];
    sieve_init(sieve);

    for (size_t i = 2; i < SIZE; ++i) {
        if (sieve[i].isPrime) {
            sieve_mark_composite(sieve, i);
            size_t next = next_prime(sieve, i);
            while (next < SIZE && next % i == 0) {
                sieve[next].isPrime = false;
                next = next_prime(sieve, i);
            }
        }
    }

    print_primes(sieve);

    free(sieve);
    return EXIT_SUCCESS;
}