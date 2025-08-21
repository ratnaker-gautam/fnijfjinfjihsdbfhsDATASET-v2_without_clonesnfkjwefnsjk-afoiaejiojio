//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000000

// Function to check if a number is prime
int is_prime(int n) {
    int i;
    for (i = 2; i <= n/2; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int i, j, count = 0;
    int primes[MAX];
    int *ptr = primes;

    // Initialize all elements to 1
    for (i = 0; i < MAX; i++) {
        *ptr++ = 1;
    }

    // Sieve of Eratosthenes algorithm
    for (i = 2; i <= sqrt(MAX); i++) {
        if (*ptr == 1) {
            for (j = i*i; j <= MAX; j += i) {
                *ptr++ = 0;
            }
        } else {
            ptr++;
        }
    }

    // Print prime numbers
    printf("Prime numbers less than or equal to %d:\n", MAX);
    for (i = 2; i <= MAX; i++) {
        if (primes[i-2] == 1) {
            printf("%d ", i);
            count++;
        }
        if (count == 10) {
            printf("\n");
            count = 0;
        }
    }

    return 0;
}