//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: mathematical
#include <stdio.h>

// Function to count the number of set bits in a given integer
int count_set_bits(unsigned int n) {
    int count = 0;
    while (n) {
        count++;
        n &= (n - 1);
    }
    return count;
}

// Function to find the nth power of a given integer
unsigned int power(unsigned int base, int exponent) {
    unsigned int result = 1;
    while (exponent-- > 0) {
        result *= base;
    }
    return result;
}

// Function to calculate the factorial of a given integer
unsigned long long factorial(int n) {
    unsigned long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    // Example usage of count_set_bits function
    unsigned int num = 0b10101010;
    int num_set_bits = count_set_bits(num);
    printf("Number of set bits in %u: %d\n", num, num_set_bits);

    // Example usage of power function
    int base = 2;
    int exponent = 5;
    unsigned int result = power(base, exponent);
    printf("2 to the power of 5: %u\n", result);

    // Example usage of factorial function
    int n = 6;
    unsigned long long fact = factorial(n);
    printf("Factorial of %d: %llu\n", n, fact);

    // Example usage of bitwise operations
    unsigned int a = 0b10101010;
    unsigned int b = 0b11110000;
    a |= b; // Bitwise OR operation
    printf("a |= b: %u\n", a);

    a &= ~b; // Bitwise AND with NOT operation
    printf("a &= ~b: %u\n", a);

    a ^= b; // Bitwise XOR operation
    printf("a ^= b: %u\n", a);

    a <<= 2; // Left shift operation
    printf("a <<= 2: %u\n", a);

    a >>= 2; // Right shift operation
    printf("a >>= 2: %u\n", a);

    return 0;
}