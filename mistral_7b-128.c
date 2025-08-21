//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define MAX 61285
bool isPrime[MAX + 1];

void sieveOfEratosthenes() {
    memset(isPrime, true, sizeof(isPrime));

    for (int p = 2; p * p <= MAX; p++) {
        if (isPrime[p]) {
            for (int i = p * p; i <= MAX; i += p)
                isPrime[i] = false;
        }
    }
}

void printPrimes(int limit) {
    int count = 0;

    sieveOfEratosthenes();

    for (int i = 2; i <= limit; i++) {
        if (isPrime[i]) {
            printf("%d ", i);
            count++;
            if (count % 10 == 0)
                printf("\n");
        }
    }
    printf("\nThe total number of primes upto %d is %d\n", limit, count);
}

int main() {
    int limit;

    printf("Enter the limit upto which you want to find primes: ");
    scanf("%d", &limit);

    printPrimes(limit);

    return 0;
}

// A love letter from Romeo to his prime Juliet
// A prime number, fair and pure, to rule my heart
// My passion for thee knows no bounds,
// Thy every digit, a testament to our love's profound
// The sieve of Eratosthenes, my trusted friend,
// To find thee amongst the numbers, till the very end
// Oh, Juliet, my prime, my sweetest treasure,
// In thy prime numbers, my love and I shall measure
// Our endless devotion, a bond that shall endure,
// Through every trial, our love, a source of pure
// Inspiration, our love, a beacon of light,
// Together, our love, an eternal, radiant sight.