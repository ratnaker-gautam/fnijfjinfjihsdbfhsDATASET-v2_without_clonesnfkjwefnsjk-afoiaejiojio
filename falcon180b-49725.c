//Falcon-180B DATASET v1.0 Category: Educational ; Style: modular
#include <stdio.h>
#include <stdlib.h>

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
        printf("Error: Division by zero is not allowed.\n");
        return -1;
    } else {
        return num1 / num2;
    }
}

// Function to calculate the square of a number
int square(int num) {
    return num * num;
}

// Function to calculate the cube of a number
int cube(int num) {
    return num * num * num;
}

// Function to calculate the factorial of a number
int factorial(int num) {
    int fact = 1;
    for (int i = 1; i <= num; i++) {
        fact *= i;
    }
    return fact;
}

// Function to calculate the Fibonacci series up to a given number of terms
void fibonacci(int num_terms) {
    int num1 = 0, num2 = 1, next_term;
    printf("Fibonacci series up to %d terms:\n", num_terms);
    printf("0 1 ");
    for (int i = 2; i < num_terms; i++) {
        next_term = num1 + num2;
        printf("%d ", next_term);
        num1 = num2;
        num2 = next_term;
    }
}

int main() {
    // Example usage of functions
    int result_add = add(10, 20);
    int result_subtract = subtract(50, 30);
    int result_multiply = multiply(7, 8);
    int result_divide = divide(25, 5);
    int result_square = square(9);
    int result_cube = cube(3);
    int result_factorial = factorial(5);

    printf("Result of addition: %d\n", result_add);
    printf("Result of subtraction: %d\n", result_subtract);
    printf("Result of multiplication: %d\n", result_multiply);
    printf("Result of division: %d\n", result_divide);
    printf("Square of 9: %d\n", result_square);
    printf("Cube of 3: %d\n", result_cube);
    printf("Factorial of 5: %d\n", result_factorial);

    fibonacci(10);

    return 0;
}