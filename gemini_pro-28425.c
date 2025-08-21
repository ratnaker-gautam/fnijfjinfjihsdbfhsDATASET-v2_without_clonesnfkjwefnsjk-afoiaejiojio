//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to find the greatest common divisor (GCD) of two numbers
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to find the least common multiple (LCM) of two numbers
int lcm(int a, int b) {
    return (a * b) / gcd(a, b);
}

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1)
        return 0;
    for (int i = 2; i <= n / 2; ++i) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate two random numbers between 1 and 100
    int a = rand_range(1, 100);
    int b = rand_range(1, 100);

    // Print the two numbers
    printf("The two numbers are %d and %d.\n", a, b);

    // Find the GCD and LCM of the two numbers
    int gcd_ab = gcd(a, b);
    int lcm_ab = lcm(a, b);

    // Print the GCD and LCM
    printf("The GCD of %d and %d is %d.\n", a, b, gcd_ab);
    printf("The LCM of %d and %d is %d.\n", a, b, lcm_ab);

    // Check if either number is prime
    int a_prime = is_prime(a);
    int b_prime = is_prime(b);

    // Print whether each number is prime
    if (a_prime)
        printf("%d is a prime number.\n", a);
    else
        printf("%d is not a prime number.\n", a);

    if (b_prime)
        printf("%d is a prime number.\n", b);
    else
        printf("%d is not a prime number.\n", b);

    return 0;
}