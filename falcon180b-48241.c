//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 10000

// Function to check if a number is prime
int isPrime(int num)
{
    int i;
    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to generate prime numbers
void generatePrimes()
{
    int i, j;
    int primes[MAX];
    int count = 0;

    // Initialize all elements as prime
    for (i = 2; i < MAX; i++) {
        primes[i] = 1;
    }

    // Check for prime numbers
    for (i = 2; i < sqrt(MAX); i++) {
        if (primes[i]) {
            for (j = i*i; j < MAX; j += i) {
                primes[j] = 0;
            }
        }
    }

    // Print prime numbers
    for (i = 2; i < MAX; i++) {
        if (primes[i]) {
            printf("%d ", i);
            count++;
        }
        if (count == 10) {
            printf("\n");
            count = 0;
        }
    }
}

int main()
{
    generatePrimes();
    return 0;
}