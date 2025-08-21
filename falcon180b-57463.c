//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the sum of two integers
int sum(int a, int b) {
    return a + b;
}

// Function to calculate the difference between two integers
int difference(int a, int b) {
    return a - b;
}

// Function to calculate the product of two integers
int product(int a, int b) {
    return a * b;
}

// Function to calculate the quotient of two integers
int quotient(int a, int b) {
    if(b == 0) {
        printf("Error: Division by zero is not allowed.\n");
        exit(1);
    }
    return a / b;
}

// Function to calculate the remainder of two integers
int remainder(int a, int b) {
    return a % b;
}

// Function to calculate the power of two integers
int power(int a, int b) {
    int result = 1;
    for(int i = 0; i < b; i++) {
        result *= a;
    }
    return result;
}

// Function to calculate the square root of an integer
int sqrt(int a) {
    if(a < 0) {
        printf("Error: Square root of negative number is not allowed.\n");
        exit(1);
    }
    return (int)sqrt(a);
}

// Function to calculate the absolute value of an integer
int abs(int a) {
    return a >= 0? a : -a;
}

// Function to calculate the factorial of an integer
int factorial(int a) {
    int result = 1;
    for(int i = 1; i <= a; i++) {
        result *= i;
    }
    return result;
}

int main() {
    int a, b;
    printf("Enter two integers: ");
    scanf("%d %d", &a, &b);

    // Test all arithmetic functions
    printf("Sum: %d\n", sum(a, b));
    printf("Difference: %d\n", difference(a, b));
    printf("Product: %d\n", product(a, b));
    printf("Quotient: %d\n", quotient(a, b));
    printf("Remainder: %d\n", remainder(a, b));
    printf("Power: %d\n", power(a, b));
    printf("Square root: %d\n", sqrt(a));
    printf("Absolute value: %d\n", abs(a));
    printf("Factorial: %d\n", factorial(a));

    return 0;
}