//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX 10000
bool isPrime[MAX + 1];

void sieve() {
    memset(isPrime, true, sizeof(isPrime));
    isPrime[0] = false;
    isPrime[1] = false;

    for (int p = 2; p * p <= MAX; ++p) {
        if (isPrime[p]) {
            for (int i = p * p; i <= MAX; i += p)
                isPrime[i] = false;
        }
    }
}

int main() {
    sieve();

    int n;
    while (1) {
        printf("Enter a number to check if it's prime: ");
        scanf("%d", &n);

        if (n < 0) {
            printf("Invalid input! Enter a positive number.\n");
            continue;
        }

        if (n > MAX) {
            printf("Maximum limit is %d\n", MAX);
            continue;
        }

        if (isPrime[n])
            printf("%d is prime\n", n);
        else
            printf("%d is not prime\n", n);
    }

    return 0;
}