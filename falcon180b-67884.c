//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_ITER 100000
#define MAX_SEED 100000

int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char* argv[]) {
    srand(time(NULL));
    int max_num = MAX_NUM;
    int max_iter = MAX_ITER;
    int max_seed = MAX_SEED;
    int num_primes = 0;
    int primes[MAX_NUM];
    int i;
    int seed;
    int num_generated = 0;
    int num_tries = 0;

    printf("Welcome to the Happy Prime Number Generator!\n");
    printf("We're going to generate %d prime numbers for you.\n", max_num);
    printf("Please wait while we generate your primes...\n");

    for (i = 2; num_primes < max_num; i++) {
        if (is_prime(i)) {
            primes[num_primes++] = i;
        }
    }

    printf("Generation complete! Here are your %d prime numbers:\n", num_primes);

    for (i = 0; i < num_primes; i++) {
        printf("%d ", primes[i]);
    }

    printf("\n");

    return 0;
}