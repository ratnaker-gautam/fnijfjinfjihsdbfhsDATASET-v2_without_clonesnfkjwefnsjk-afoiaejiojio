//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdint.h>

#define MAX 1000000
#define MAX_ITER 1000

typedef struct {
    uint64_t value;
    int is_prime;
} prime_t;

void init_primes(prime_t primes[]) {
    for (int i = 0; i < MAX; i++) {
        primes[i].value = i;
        primes[i].is_prime = 1;
    }
}

int is_prime(uint64_t n) {
    int is_prime = 1;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            is_prime = 0;
            break;
        }
    }
    return is_prime;
}

int main(int argc, char* argv[]) {
    prime_t primes[MAX];
    init_primes(primes);

    srand(time(NULL));
    for (int i = 0; i < MAX; i++) {
        int j = rand() % MAX;
        prime_t temp = primes[i];
        primes[i] = primes[j];
        primes[j] = temp;
    }

    for (int i = 0; i < MAX; i++) {
        if (primes[i].is_prime == 1) {
            printf("%llu ", primes[i].value);
        }
    }

    return 0;
}