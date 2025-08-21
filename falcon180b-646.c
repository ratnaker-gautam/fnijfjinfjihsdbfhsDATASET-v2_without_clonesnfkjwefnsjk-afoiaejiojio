//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define TRUE 1
#define FALSE 0

#define MAX_PRIMES 100000
#define MAX_TRIALS 100
#define MAX_FACTOR_TRIALS 10
#define MAX_NUM_TRIALS 100

int primes[MAX_PRIMES];
int num_primes = 0;

int is_prime(int n) {
    if (n <= 1) {
        return FALSE;
    }
    if (n == 2) {
        return TRUE;
    }
    if (n % 2 == 0) {
        return FALSE;
    }
    int s = sqrt(n);
    for (int i = 3; i <= s; i += 2) {
        if (n % i == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

void generate_primes() {
    primes[num_primes++] = 2;
    for (int i = 3; i <= INT_MAX; i += 2) {
        if (is_prime(i)) {
            primes[num_primes++] = i;
        }
    }
}

int main() {
    srand(time(NULL));
    generate_primes();
    int n = rand() % MAX_PRIMES + 1;
    int num_trials = rand() % MAX_TRIALS + 1;
    int num_factor_trials = rand() % MAX_FACTOR_TRIALS + 1;
    int num_num_trials = rand() % MAX_NUM_TRIALS + 1;

    printf("Prime number %d: %d\n", n, primes[n - 1]);
    printf("Number of trials: %d\n", num_trials);
    printf("Number of factor trials: %d\n", num_factor_trials);
    printf("Number of number trials: %d\n", num_num_trials);

    int num_factors = 0;
    int num_numbers = 0;
    for (int i = 0; i < num_trials; i++) {
        int num = rand() % MAX_PRIMES + 1;
        if (is_prime(num)) {
            num_factors++;
        }
    }
    for (int i = 0; i < num_num_trials; i++) {
        int num = rand() % MAX_PRIMES + 1;
        if (is_prime(num)) {
            num_numbers++;
        }
    }

    printf("Number of factors: %d\n", num_factors);
    printf("Number of numbers: %d\n", num_numbers);

    return 0;
}