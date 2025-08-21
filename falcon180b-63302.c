//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUMBER 1000000
#define TRUE 1
#define FALSE 0

int is_prime(int num) {
    int i;
    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

int main() {
    int i, j, count = 0;
    int primes[MAX_NUMBER];
    srand(time(NULL));

    // Initialize all elements to TRUE
    for (i = 0; i < MAX_NUMBER; i++) {
        primes[i] = TRUE;
    }

    // Sieve of Eratosthenes algorithm
    for (i = 2; i <= sqrt(MAX_NUMBER); i++) {
        if (primes[i]) {
            for (j = i * i; j <= MAX_NUMBER; j += i) {
                primes[j] = FALSE;
            }
        }
    }

    // Generate prime numbers
    for (i = 2; i <= MAX_NUMBER; i++) {
        if (primes[i]) {
            printf("%d\n", i);
            count++;
        }
    }

    if (count == 0) {
        printf("No prime numbers found.\n");
    }

    return 0;
}