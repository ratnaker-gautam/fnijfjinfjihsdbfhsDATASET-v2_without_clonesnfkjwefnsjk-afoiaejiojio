//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

// Function Prototypes
double add(double x, double y);
double subtract(double x, double y);
double multiply(double x, double y);
double divide(double x, double y);
double power(double x, double y);
double squareRoot(double x);

// Main Function
int main() {
    char input[100];
    double num1, num2, result;
    int choice;

    printf("Enter first number: ");
    scanf("%lf", &num1);

    printf("Enter operation (+, -, *, /, ^, sqrt): ");
    scanf(" %c", &choice);

    if (choice == '+')
        result = add(num1, num2);
    else if (choice == '-')
        result = subtract(num1, num2);
    else if (choice == '*')
        result = multiply(num1, num2);
    else if (choice == '/')
        result = divide(num1, num2);
    else if (choice == '^')
        result = power(num1, num2);
    else if (choice =='s' || choice == 'S')
        result = squareRoot(num1);
    else
        printf("Invalid operation!\n");

    printf("Result: %lf\n", result);

    return 0;
}

// Function Definitions
double add(double x, double y) {
    return x + y;
}

double subtract(double x, double y) {
    return x - y;
}

double multiply(double x, double y) {
    return x * y;
}

double divide(double x, double y) {
    if (y == 0) {
        printf("Error! Division by zero.\n");
        exit(1);
    }
    return x / y;
}

double power(double x, double y) {
    return pow(x, y);
}

double squareRoot(double x) {
    return sqrt(x);
}