//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: relaxed
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to check if a number is prime
bool is_prime(unsigned int num) {
    if (num <= 1) {
        return false;
    }
    for (unsigned int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to generate next prime number
unsigned int next_prime(unsigned int num) {
    while (!is_prime(num)) {
        num++;
    }
    return num;
}

int main(void) {
    srand(time(NULL));
    int count = 0;
    int max = 10000;
    unsigned int prime = 2;

    printf("Generating %d random prime numbers below %d:\n", max, max);

    for (int i = 0; i < max; i++) {
        prime = next_prime(prime);
        if (is_prime(prime)) {
            printf("%d ", prime);
            count++;
        }
        if (count % 20 == 0) {
            printf("\n");
        }
    }

    printf("\nDone!\n");

    return EXIT_SUCCESS;
}

// This is a comment
// It's just some text explaining what the code does
// You can add as many comments as you like!