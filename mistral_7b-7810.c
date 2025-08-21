//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX 100000
#define SIEVE_THRESHOLD 10

bool is_prime[MAX + 1];

void sieve_algorithm() {
    memset(is_prime, true, sizeof(is_prime));

    is_prime[0] = false;
    is_prime[1] = false;

    for (int i = 2; i <= sqrt(MAX); i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= MAX; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    sieve_algorithm();

    int num, limit;

    printf("Enter the number up to which you want to find prime numbers: ");
    scanf("%d", &limit);

    printf("Prime numbers up to %d:\n", limit);

    for (int i = 0; i <= limit; i++) {
        if (is_prime[i]) {
            num = i;
            printf("%d ", num);

            // Paranoid check: Make sure the number generated is within the limit
            if (num > limit) {
                printf("Error: Number generated is greater than the limit!\n");
                exit(EXIT_FAILURE);
            }
        }
    }

    printf("\n");

    return 0;
}