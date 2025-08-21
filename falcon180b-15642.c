//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double square_root(double a);
double power(double a, double b);
double factorial(int n);

// Main function
int main() {
    double num1, num2;
    char operation;

    printf("Welcome to the Retro Scientific Calculator!\n\n");
    do {
        printf("Enter the first number: ");
        scanf("%lf", &num1);

        printf("Enter the operation (+, -, *, /, sqrt, ^, fact): ");
        scanf(" %c", &operation);

        if(operation == '+') {
            printf("Enter the second number: ");
            scanf("%lf", &num2);
            printf("Result: %lf\n", add(num1, num2));
        } else if(operation == '-') {
            printf("Enter the second number: ");
            scanf("%lf", &num2);
            printf("Result: %lf\n", subtract(num1, num2));
        } else if(operation == '*') {
            printf("Enter the second number: ");
            scanf("%lf", &num2);
            printf("Result: %lf\n", multiply(num1, num2));
        } else if(operation == '/') {
            printf("Enter the second number: ");
            scanf("%lf", &num2);
            printf("Result: %lf\n", divide(num1, num2));
        } else if(operation =='s' || operation == 'S') {
            printf("Enter the number: ");
            scanf("%lf", &num1);
            printf("Result: %lf\n", square_root(num1));
        } else if(operation == 'p' || operation == 'P') {
            printf("Enter the base number: ");
            scanf("%lf", &num1);
            printf("Enter the power: ");
            scanf("%lf", &num2);
            printf("Result: %lf\n", power(num1, num2));
        } else if(operation == 'f' || operation == 'F') {
            int n;
            printf("Enter the number: ");
            scanf("%d", &n);
            printf("Result: %d\n", factorial(n));
        } else {
            printf("Invalid operation. Please try again.\n");
        }

        printf("\nDo you want to continue? (y/n): ");
        scanf(" %c", &operation);

    } while(operation == 'y' || operation == 'Y');

    return 0;
}

// Function definitions
double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    if(b == 0) {
        printf("Error: Division by zero is not allowed.\n");
        return 0;
    }
    return a / b;
}

double square_root(double a) {
    return sqrt(a);
}

double power(double a, double b) {
    return pow(a, b);
}

double factorial(int n) {
    double result = 1;
    for(int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}