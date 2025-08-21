//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

// Function to print binary representation of a number
void print_binary(unsigned int n) {
    if (n == 0) {
        printf("0");
        return;
    }
    if (n == 1) {
        printf("1");
        return;
    }

    print_binary(n >> 1);
    printf("%d", n & 1);
}

// Function to check if a number is even
int is_even(unsigned int n) {
    return (n & 1) == 0;
}

// Function to check if a number is odd
int is_odd(unsigned int n) {
    return (n & 1) == 1;
}

// Function to swap two numbers
void swap(unsigned int *a, unsigned int *b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to find the maximum of two numbers
unsigned int max(unsigned int a, unsigned int b) {
    return (a > b) ? a : b;
}

// Function to find the minimum of two numbers
unsigned int min(unsigned int a, unsigned int b) {
    return (a < b) ? a : b;
}

// Function to find the greatest common divisor of two numbers
unsigned int gcd(unsigned int a, unsigned int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// Function to find the least common multiple of two numbers
unsigned int lcm(unsigned int a, unsigned int b) {
    return (a * b) / gcd(a, b);
}

int main() {
    // Example 1: Printing binary representation of a number
    printf("Binary representation of 10: ");
    print_binary(10);
    printf("\n");

    // Example 2: Checking if a number is even
    if (is_even(10)) {
        printf("10 is even\n");
    } else {
        printf("10 is odd\n");
    }

    // Example 3: Checking if a number is odd
    if (is_odd(11)) {
        printf("11 is odd\n");
    } else {
        printf("11 is even\n");
    }

    // Example 4: Swapping two numbers
    int a = 10, b = 20;
    printf("Before swapping: a = %d, b = %d\n", a, b);
    swap(&a, &b);
    printf("After swapping: a = %d, b = %d\n", a, b);

    // Example 5: Finding the maximum of two numbers
    printf("Maximum of 10 and 20: %d\n", max(10, 20));

    // Example 6: Finding the minimum of two numbers
    printf("Minimum of 10 and 20: %d\n", min(10, 20));

    // Example 7: Finding the greatest common divisor of two numbers
    printf("Greatest common divisor of 10 and 20: %d\n", gcd(10, 20));

    // Example 8: Finding the least common multiple of two numbers
    printf("Least common multiple of 10 and 20: %d\n", lcm(10, 20));

    return 0;
}