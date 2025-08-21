//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: Dennis Ritchie
#include <stdio.h>

// Function to add two numbers
int add(int num1, int num2) {
    return num1 + num2;
}

// Function to subtract two numbers
int subtract(int num1, int num2) {
    return num1 - num2;
}

// Function to multiply two numbers
int multiply(int num1, int num2) {
    return num1 * num2;
}

// Function to divide two numbers
int divide(int num1, int num2) {
    if (num2 == 0) {
        printf("Cannot divide by zero.\n");
        return 0;
    }
    return num1 / num2;
}

// Function to calculate the modulus of two numbers
int modulus(int num1, int num2) {
    if (num2 == 0) {
        printf("Cannot divide by zero.\n");
        return 0;
    }
    return num1 % num2;
}

// Function to calculate the power of a number
int power(int num, int exponent) {
    if (exponent == 0) {
        return 1;
    }
    return num * power(num, exponent - 1);
}

// Function to calculate the factorial of a number
int factorial(int num) {
    if (num == 0) {
        return 1;
    }
    return num * factorial(num - 1);
}

int main() {
    // Example usage of the functions
    int num1 = 10;
    int num2 = 5;
    printf("Addition: %d\n", add(num1, num2));
    printf("Subtraction: %d\n", subtract(num1, num2));
    printf("Multiplication: %d\n", multiply(num1, num2));
    printf("Division: %d\n", divide(num1, num2));
    printf("Modulus: %d\n", modulus(num1, num2));
    printf("Power: %d\n", power(num1, num2));
    printf("Factorial: %d\n", factorial(num1));

    return 0;
}