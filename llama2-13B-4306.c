//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a given integer
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the sum of the digits of a given integer
int sum_digits(int n) {
    int sum = 0;
    while (n != 0) {
        sum = (sum + (n % 10)) % 10;
        n /= 10;
    }
    return sum;
}

// Function to calculate the product of two given integers
int product(int a, int b) {
    return a * b;
}

// Function to calculate the greatest common divisor of two given integers
int gcd(int a, int b) {
    if (a == 0) {
        return b;
    } else if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

int main() {
    int n, m, p, q;

    // Exercise 1: Calculate the factorial of 5
    n = 5;
    printf("The factorial of 5 is: %d\n", factorial(n));

    // Exercise 2: Calculate the sum of the digits of 123
    m = 123;
    printf("The sum of the digits of 123 is: %d\n", sum_digits(m));

    // Exercise 3: Calculate the product of 4 and 9
    p = 4;
    q = 9;
    printf("The product of 4 and 9 is: %d\n", product(p, q));

    // Exercise 4: Calculate the greatest common divisor of 12 and 18
    n = 12;
    m = 18;
    printf("The greatest common divisor of 12 and 18 is: %d\n", gcd(n, m));

    return 0;
}