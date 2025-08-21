//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUMBERS 1000000

int isPrime(int n) {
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

int main() {
    int primes[MAX_NUMBERS];
    int count = 0;
    int num;

    // Generate prime numbers
    for (int i = 2; count < MAX_NUMBERS; i++) {
        if (isPrime(i)) {
            primes[count] = i;
            count++;
        }
    }

    // Print prime numbers
    printf("Prime numbers up to %d:\n", MAX_NUMBERS);
    for (int i = 0; i < count; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");

    // Get user input
    printf("Enter a number: ");
    scanf("%d", &num);

    // Check if user input is prime
    if (isPrime(num)) {
        printf("%d is a prime number.\n", num);
    } else {
        printf("%d is not a prime number.\n", num);
    }

    return 0;
}