//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: detailed
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>

#define MAX 100000
bool isPrime[MAX + 1];

void sieveOfEratosthenes(int limit) {
    int p;

    memset(isPrime, true, sizeof(isPrime));

    if (limit > MAX) {
        printf("Invalid limit\n");
        exit(EXIT_FAILURE);
    }

    isPrime[0] = false;
    isPrime[1] = false;

    for (int p = 2; p * p <= limit; p++) {
        if (isPrime[p]) {
            for (int i = p * p; i <= limit; i += p)
                isPrime[i] = false;
        }
    }
}

int main() {
    int num, limit;

    printf("Enter the limit: ");
    scanf("%d", &limit);

    sieveOfEratosthenes(limit);

    printf("Enter a number to check: ");
    scanf("%d", &num);

    if (num <= 0) {
        printf("Invalid number\n");
        return EXIT_FAILURE;
    }

    if (isPrime[num])
        printf("%d is a prime number.\n", num);
    else
        printf("%d is not a prime number.\n", num);

    return EXIT_SUCCESS;
}