//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PRIMES 1000
#define MAX_ITERATIONS 1000000

int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int primes[MAX_PRIMES] = {2};
    int num_primes = 1;
    int num_iterations = 0;

    while (num_iterations < MAX_ITERATIONS && num_primes < MAX_PRIMES) {
        int num = rand() % 1000000 + 2;
        int is_prime_flag = 1;

        for (int i = 0; i < num_primes; i++) {
            if (primes[i] == num) {
                is_prime_flag = 0;
                break;
            }
        }

        if (is_prime_flag && is_prime(num)) {
            primes[num_primes++] = num;
        }

        num_iterations++;
    }

    printf("Generated %d prime numbers:\n", num_primes);
    for (int i = 0; i < num_primes; i++) {
        printf("%d ", primes[i]);
    }

    return 0;
}