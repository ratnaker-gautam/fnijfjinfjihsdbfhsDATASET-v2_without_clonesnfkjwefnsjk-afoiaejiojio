//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PRIMES 10000
#define MAX_NUM 1000000

typedef struct {
    int num;
    int is_prime;
} Prime;

Prime primes[MAX_PRIMES];

void init() {
    for (int i = 0; i < MAX_PRIMES; i++) {
        primes[i].num = 0;
        primes[i].is_prime = 1;
    }
    primes[0].num = 2;
    primes[1].num = 3;
}

void generate_primes() {
    int count = 2;
    int num = 5;

    while (count < MAX_PRIMES) {
        int is_prime = 1;

        for (int i = 0; i < count; i++) {
            if (primes[i].num == num) {
                is_prime = 0;
                break;
            }

            if (num % primes[i].num == 0) {
                is_prime = 0;
                break;
            }
        }

        if (is_prime) {
            primes[count].num = num;
            primes[count].is_prime = 1;
            count++;
        }

        num += 2;
    }
}

int main() {
    srand(time(NULL));

    init();
    generate_primes();

    int num_primes = 0;
    int max_prime = 0;

    for (int i = 0; i < MAX_PRIMES; i++) {
        if (primes[i].is_prime) {
            num_primes++;
            if (primes[i].num > max_prime) {
                max_prime = primes[i].num;
            }
        }
    }

    printf("Generated %d prime numbers up to %d\n", num_primes, MAX_NUM);
    printf("Largest prime number: %d\n", max_prime);

    return 0;
}