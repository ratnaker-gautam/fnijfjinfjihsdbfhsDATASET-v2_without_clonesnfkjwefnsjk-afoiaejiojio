//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 1000
#define MAX_FACTOR 1000

int main() {
    int tries = 0;
    int factor = 0;
    int count = 0;
    int i;

    // Initialize random number generator
    srand(time(NULL));

    // Loop until we have tried enough times or found a factor
    for (i = 0; i < MAX_TRIES; i++) {
        // Generate a random number between 2 and MAX_FACTOR
        factor = rand() % MAX_FACTOR + 2;

        // Check if the number is prime
        if (isPrime(factor)) {
            count++;
        }

        tries++;
        if (tries >= MAX_TRIES) {
            break;
        }
    }

    // Calculate the probability of an alien invasion
    double probability = (double)count / MAX_TRIES * 100;

    // Print the results
    printf("After %d tries, we found %d prime factors.\n", MAX_TRIES, count);
    printf("The probability of an alien invasion is %.2f%%\n", probability);

    return 0;
}

int isPrime(int n) {
    if (n <= 1) {
        return 0;
    }

    int i;
    for (i = 2; i <= n / 2; i++) {
        if (n % i == 0) {
            return 0;
        }
    }

    return 1;
}