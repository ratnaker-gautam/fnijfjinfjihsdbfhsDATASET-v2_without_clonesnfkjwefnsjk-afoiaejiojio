//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: automated
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX 100000
bool is_prime[MAX + 1];

void sieve_of_eratosthenes() {
    memset(is_prime, true, sizeof(is_prime));
    is_prime[0] = false;
    is_prime[1] = false;

    for (int p = 2; p * p <= MAX; ++p) {
        if (is_prime[p]) {
            for (int i = p * p; i <= MAX; i += p) {
                is_prime[i] = false;
            }
        }
    }
}

int main() {
    sieve_of_eratosthenes();

    printf("Prime numbers up to %d:\n", MAX);
    for (int i = 0; i <= MAX; ++i) {
        if (is_prime[i]) {
            printf("%d ", i);
            if (i % 10 == 0) {
                printf("\n");
            }
        }
    }

    printf("\n");

    clock_t start = clock();

    int target_number;
    printf("Enter a target number: ");
    scanf("%d", &target_number);

    int prime_factor = 2;
    while (true) {
        if (is_prime[target_number % prime_factor]) {
            printf("The prime factorization of %d is: ", target_number);
            int exponent = 0;
            while (target_number % prime_factor == 0) {
                target_number /= prime_factor;
                printf("%d ", prime_factor);
                exponent++;
            }
            printf("^%d", exponent);
            break;
        }
        prime_factor++;
    }

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nComputation time: %f seconds\n", time_taken);

    return 0;
}