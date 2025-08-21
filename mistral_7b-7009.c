//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: ultraprecise
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LIMIT 1000000000LL // Set the maximum limit here

typedef struct {
    bool isPrime;
    long long num;
} Number;

void sieveOfEratosthenes(Number *numbers, long long limit) {
    long long i, j, root;

    for (i = 0; i < limit + 1; i++) {
        numbers[i].num = i;
        numbers[i].isPrime = true;
    }

    root = sqrt(limit);

    for (i = 2; i <= root; i++) {
        if (numbers[i].isPrime) {
            for (j = i * i; j <= limit; j += i) {
                numbers[j].isPrime = false;
            }
        }
    }
}

void printPrimes(Number *numbers, long long limit) {
    long long i;

    printf("Prime Numbers up to %lld:\n", limit);

    for (i = 2; i <= limit; i++) {
        if (numbers[i].isPrime) {
            printf("%lld ", numbers[i].num);
        }
    }

    printf("\n");
}

int main() {
    Number *numbers;
    long long limit;

    srand(time(NULL));

    limit = MAX_LIMIT;

    numbers = malloc((limit + 1) * sizeof(Number));

    if (numbers == NULL) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    sieveOfEratosthenes(numbers, limit);
    printPrimes(numbers, limit);

    free(numbers);

    return EXIT_SUCCESS;
}