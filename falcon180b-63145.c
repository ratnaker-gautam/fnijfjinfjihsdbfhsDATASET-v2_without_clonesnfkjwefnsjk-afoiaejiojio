//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_NUM 1000000

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) {
        return false;
    }
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to generate prime numbers
void* generatePrimes(void* arg) {
    int start = *(int*) arg;
    int end = start + MAX_NUM / 2;
    int count = 0;
    int *primes = malloc(MAX_NUM * sizeof(int));

    for (int i = start; i < end; i++) {
        if (isPrime(i)) {
            primes[count++] = i;
        }
    }

    pthread_t thread;
    pthread_create(&thread, NULL, generatePrimes, primes);
    pthread_join(thread, NULL);

    free(primes);
    return NULL;
}

int main() {
    pthread_t thread;
    int *primes = malloc(MAX_NUM * sizeof(int));

    printf("Generating prime numbers...\n");
    pthread_create(&thread, NULL, generatePrimes, primes);
    pthread_join(thread, NULL);

    printf("Prime numbers:\n");
    for (int i = 0; i < MAX_NUM; i++) {
        if (primes[i]!= 0) {
            printf("%d ", primes[i]);
        }
    }

    free(primes);
    return 0;
}