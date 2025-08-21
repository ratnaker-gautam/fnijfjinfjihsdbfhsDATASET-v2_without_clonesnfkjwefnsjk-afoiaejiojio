//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Modular arithmetic functions
int modular_add(int a, int b, int n) {
    return (a + b) % n;
}

int modular_subtract(int a, int b, int n) {
    return (a - b) % n;
}

int modular_multiply(int a, int b, int n) {
    return (a * b) % n;
}

int modular_divide(int a, int b, int n) {
    return (a / b) % n;
}

// Main function
int main() {
    int num1, num2, result;
    int n = 10; // Modulus

    // Exercise 1: Modular addition
    printf("Exercise 1: Addition\n");
    num1 = 3;
    num2 = 5;
    result = modular_add(num1, num2, n);
    printf("Result: %d\n", result);

    // Exercise 2: Modular subtraction
    printf("Exercise 2: Subtraction\n");
    num1 = 7;
    num2 = 3;
    result = modular_subtract(num1, num2, n);
    printf("Result: %d\n", result);

    // Exercise 3: Modular multiplication
    printf("Exercise 3: Multiplication\n");
    num1 = 2;
    num2 = 5;
    result = modular_multiply(num1, num2, n);
    printf("Result: %d\n", result);

    // Exercise 4: Modular division
    printf("Exercise 4: Division\n");
    num1 = 12;
    num2 = 3;
    result = modular_divide(num1, num2, n);
    printf("Result: %d\n", result);

    return 0;
}