//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_PRIMES 100000

int is_prime(int num);
void generate_primes(int primes[]);

int main() {
    int primes[MAX_PRIMES];
    int num_primes = 0;
    srand(time(NULL));

    for (int i = 2; i <= MAX_NUM && num_primes < MAX_PRIMES; i++) {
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

    int sqrt_num = sqrt(num);
    for (int i = 2; i <= sqrt_num; i++) {
        if (num % i == 0) {
            return 0;
        }
    }

    return 1;
}

void generate_primes(int primes[]) {
    int num_primes = 0;
    primes[num_primes++] = 2;

    for (int i = 3; i <= MAX_NUM && num_primes < MAX_PRIMES; i += 2) {
        if (is_prime(i)) {
            primes[num_primes++] = i;
        }
    }
}