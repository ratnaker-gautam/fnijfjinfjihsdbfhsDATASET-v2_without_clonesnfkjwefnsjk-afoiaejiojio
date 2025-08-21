//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_NUMBERS 1000000
#define MAX_PRIMES 100

bool is_prime(int n) {
    if (n <= 1) {
        return false;
    }

    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return false;
        }
    }

    return true;
}

int main() {
    srand(time(NULL));

    int primes[MAX_PRIMES];
    int num_primes = 0;

    for (int i = 2; num_primes < MAX_PRIMES; i++) {
        if (is_prime(i)) {
            primes[num_primes++] = i;
        }
    }

    int num_numbers = rand() % (MAX_NUMBERS - 10) + 10;

    printf("Generating %d prime numbers out of %d...\n", num_primes, MAX_PRIMES);

    for (int i = 0; i < num_numbers; i++) {
        int num = rand() % MAX_NUMBERS;

        bool is_prime_num = true;

        for (int j = 0; j < num_primes; j++) {
            if (num % primes[j] == 0) {
                is_prime_num = false;
                break;
            }
        }

        if (is_prime_num) {
            printf("%d ", num);
        }
    }

    printf("\nDone.\n");

    return 0;
}