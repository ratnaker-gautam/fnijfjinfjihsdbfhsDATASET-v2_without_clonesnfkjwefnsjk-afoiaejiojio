//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PRIMES 1000000
#define MAX_NUM 1000000

// Function to check if a number is prime
int is_prime(int n) {
    int i;
    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to generate prime numbers
void generate_primes() {
    int i, j, count = 0;
    int primes[MAX_PRIMES];
    int num = 2;

    // Add the first prime number to the array
    primes[count++] = 2;

    // Generate prime numbers up to MAX_NUM
    while (num <= MAX_NUM) {
        if (is_prime(num)) {
            primes[count++] = num;
        }
        num++;
    }

    // Print the prime numbers
    for (i = 0; i < count; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d ", primes[i]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time
    generate_primes(); // Generate prime numbers
    return 0;
}