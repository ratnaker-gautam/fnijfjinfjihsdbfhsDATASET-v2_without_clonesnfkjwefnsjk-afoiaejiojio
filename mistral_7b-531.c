//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#define MAX_NUM 1000000
#define LINES_PER_PAGE 20

bool is_prime[MAX_NUM + 1];

void sieve_of_eratosthenes(void) {
    memset(is_prime, true, sizeof(is_prime));

    for (int p = 2; p * p <= MAX_NUM; ++p) {
        if (is_prime[p]) {
            for (int i = p * p; i <= MAX_NUM; i += p)
                is_prime[i] = false;
        }
    }
}

void print_primes(void) {
    int count = 0;
    printf("Prime numbers up to %d:\n", MAX_NUM);

    for (int i = 2; i <= MAX_NUM; ++i) {
        if (is_prime[i]) {
            printf("%d ", i);
            ++count;

            if (count % LINES_PER_PAGE == 0)
                printf("\n");
        }
    }
    printf("\n");
}

int main(void) {
    clock_t start = clock();

    sieve_of_eratosthenes();
    print_primes();

    clock_t end = clock();
    double time_taken = (end - start) / (double)CLOCKS_PER_SEC;
    printf("Total time taken: %.9f seconds.\n", time_taken);

    return EXIT_SUCCESS;
}