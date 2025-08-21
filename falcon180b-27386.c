//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUM 1000000
#define PRIMES_PER_LINE 10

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

int main() {
    int num_primes = 0;
    int primes[MAX_NUM];
    int i, j, k, count = 0;
    srand(time(NULL));

    for (i = 2; num_primes < MAX_NUM; i++) {
        if (is_prime(i)) {
            primes[num_primes++] = i;
        }
    }

    printf("Prime numbers between 2 and %d:\n", MAX_NUM);
    for (i = 0; i < num_primes; i++) {
        for (j = i + 1; j < num_primes; j++) {
            if (primes[j] - primes[i] == 2) {
                k = primes[i] + 2;
                while (is_prime(k)) {
                    primes[num_primes++] = k;
                    k += 2;
                }
            }
        }
        count += PRIMES_PER_LINE;
        if (count == PRIMES_PER_LINE) {
            printf("\n");
            count = 0;
        }
        printf("%d ", primes[i]);
    }

    return 0;
}