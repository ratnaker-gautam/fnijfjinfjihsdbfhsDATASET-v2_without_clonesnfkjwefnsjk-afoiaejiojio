//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 10000

int is_prime(int num);
void generate_primes(int primes[], int num_primes);

int main() {
    int primes[MAX_PRIMES];
    int num_primes = 0;
    srand(time(NULL));

    for (int i = 2; num_primes < MAX_PRIMES; i++) {
        if (is_prime(i)) {
            primes[num_primes++] = i;
        }
    }

    printf("Generated %d prime numbers:\n", num_primes);
    for (int i = 0; i < num_primes; i++) {
        printf("%d ", primes[i]);
    }

    return 0;
}

int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }

    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) {
            return 0;
        }
    }

    return 1;
}

void generate_primes(int primes[], int num_primes) {
    int num = rand() % MAX_NUM + 2;

    if (is_prime(num)) {
        primes[num_primes++] = num;
    }

    if (num_primes < MAX_PRIMES) {
        generate_primes(primes, num_primes);
    }
}