//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate the factorial of a given number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the sum of the digits of a given number
int sum_digits(int n) {
    int sum = 0;
    while (n != 0) {
        sum = (sum + (n % 10)) % 10;
        n /= 10;
    }
    return sum;
}

// Function to calculate the greatest common divisor of two given numbers
int gcd(int a, int b) {
    while (a > b) {
        a /= 10;
        b /= 10;
    }
    return a * b;
}

int main() {
    int n, m, k, sum, gcd_res;

    // Exercise 1: Calculate the factorial of 5
    n = 5;
    sum = factorial(n);
    printf("The factorial of 5 is: %d\n", sum);

    // Exercise 2: Calculate the sum of the digits of 123
    m = 123;
    sum = sum_digits(m);
    printf("The sum of the digits of 123 is: %d\n", sum);

    // Exercise 3: Calculate the greatest common divisor of 12 and 18
    k = 12;
    gcd_res = gcd(k, 18);
    printf("The greatest common divisor of 12 and 18 is: %d\n", gcd_res);

    return 0;
}