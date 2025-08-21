//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUM 10000000
#define NUM_PRIMES 1000
#define MAX_ITER 1000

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

// Function to generate a random prime number
int generate_prime() {
    int n;
    do {
        n = rand() % MAX_NUM + 2; // Start with odd numbers greater than 1
    } while (!is_prime(n));
    return n;
}

// Function to generate a list of prime numbers
int *generate_primes(int num_primes) {
    int i, j, count = 0;
    int *primes = (int *) malloc(num_primes * sizeof(int));
    if (primes == NULL) {
        printf("Error: Unable to allocate memory.\n");
        exit(1);
    }
    srand(time(NULL)); // Seed the random number generator
    for (i = 0; i < num_primes; i++) {
        primes[i] = generate_prime();
        count++;
    }
    return primes;
}

// Function to print a list of prime numbers
void print_primes(int *primes, int num_primes) {
    int i;
    printf("List of %d prime numbers:\n", num_primes);
    for (i = 0; i < num_primes; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");
}

int main() {
    int num_primes = NUM_PRIMES;
    int *primes = generate_primes(num_primes);
    print_primes(primes, num_primes);
    free(primes);
    return 0;
}