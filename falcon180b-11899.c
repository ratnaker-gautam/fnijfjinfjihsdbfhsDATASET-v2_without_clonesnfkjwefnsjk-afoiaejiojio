//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to check if a number is prime
int isPrime(int n) {
    int i;
    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int n, count = 0, primes[1000];
    srand(time(0));

    // Fill array with random numbers between 1 and 1000
    for (int i = 0; i < 1000; i++) {
        primes[i] = rand() % 1000 + 1;
    }

    // Sort the array in ascending order
    for (int i = 0; i < 999; i++) {
        for (int j = i + 1; j < 1000; j++) {
            if (primes[i] > primes[j]) {
                int temp = primes[i];
                primes[i] = primes[j];
                primes[j] = temp;
            }
        }
    }

    // Print the prime numbers
    for (int i = 0; i < 1000; i++) {
        if (isPrime(primes[i])) {
            printf("%d ", primes[i]);
            count++;
        }
    }

    if (count == 0) {
        printf("No prime numbers found.\n");
    }

    return 0;
}