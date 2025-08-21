//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

// Function to check if a number is prime
int is_prime(int num) {
    int i;
    if (num <= 1) {
        return 0;
    }
    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to find the largest prime factor of a number
int largest_prime_factor(int num) {
    int i;
    for (i = num; i >= 2; i--) {
        if (is_prime(i) && num % i == 0) {
            return i;
        }
    }
    return 1;
}

int main(int argc, char *argv[]) {
    int num, sum = 0, i;
    char str[100];

    // Seed random number generator
    srand(time(NULL));

    // Generate random number
    num = rand() % 100 + 1;

    printf("Random number generated: %d\n", num);

    // Find largest prime factor of the number
    printf("Largest prime factor of %d: %d\n", num, largest_prime_factor(num));

    // Initialize string with random characters
    for (i = 0; i < 100; i++) {
        str[i] = rand() % 26 + 'a';
    }

    // Print the random string
    printf("\nRandom string: ");
    for (i = 0; i < 100; i++) {
        printf("%c", str[i]);
    }

    // Find sum of digits in the number
    while (num > 0) {
        sum += num % 10;
        num /= 10;
    }

    // Print the sum of digits
    printf("\nSum of digits in %d: %d\n", num, sum);

    return 0;
}