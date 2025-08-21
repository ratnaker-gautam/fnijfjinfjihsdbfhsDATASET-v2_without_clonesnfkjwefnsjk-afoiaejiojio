//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_FACTOR 1000
#define MAX_PRIMES 100

int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }
    int i;
    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int num = rand() % MAX_NUM + 1;
    int factors[MAX_FACTOR];
    int num_factors = 0;
    int num_primes = 0;
    int primes[MAX_PRIMES];

    printf("Random number: %d\n", num);
    printf("Factors:\n");

    int factor = 2;
    while (num > 1) {
        if (num % factor == 0 && is_prime(factor)) {
            factors[num_factors++] = factor;
            num /= factor;
        } else {
            factor++;
        }
    }

    if (num > 1) {
        factors[num_factors++] = num;
    }

    printf("Prime factors:\n");
    for (int i = 0; i < num_factors; i++) {
        printf("%d ", factors[i]);
    }

    return 0;
}