//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_PRIMES 10000
#define MAX_TRIES 10000

int is_prime(int num);
int generate_prime(int *prime_list, int num_primes);

int main() {
    int prime_list[MAX_PRIMES];
    int num_primes = 0;
    int i, j, num;
    int tries = 0;

    srand(time(NULL));

    printf("Generating %d prime numbers...\n", MAX_PRIMES);

    for (i = 0; i < MAX_PRIMES; i++) {
        num = rand() % MAX_NUMBERS;
        if (is_prime(num)) {
            prime_list[i] = num;
            num_primes++;
        } else {
            tries++;
        }
    }

    printf("Generated %d prime numbers in %d tries.\n", num_primes, tries);

    for (i = 0; i < num_primes; i++) {
        printf("%d\n", prime_list[i]);
    }

    return 0;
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

int generate_prime(int *prime_list, int num_primes) {
    int num;
    int tries = 0;

    while (num_primes > 0 && tries < MAX_TRIES) {
        num = rand() % MAX_NUMBERS;
        if (is_prime(num)) {
            prime_list[num_primes - 1] = num;
            num_primes--;
        } else {
            tries++;
        }
    }

    return num_primes;
}