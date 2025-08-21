//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_TRIALS 1000

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to generate random prime numbers
int generate_prime() {
    int n = rand() % MAX_NUM + 2;
    int trials = 0;
    while (!is_prime(n) && trials < MAX_TRIALS) {
        n = rand() % MAX_NUM + 2;
        trials++;
    }
    return n;
}

int main() {
    srand(time(NULL));
    int num_primes = 0;
    int primes[MAX_NUM];
    int i = 0;

    // Generate and print random prime numbers
    while (num_primes < 10) {
        int prime = generate_prime();
        if (prime > 0) {
            primes[i++] = prime;
            num_primes++;
            printf("%d\n", prime);
        }
    }

    // Print the list of prime numbers
    printf("List of prime numbers:\n");
    for (int j = 0; j < i; j++) {
        printf("%d ", primes[j]);
    }
    printf("\n");

    return 0;
}