//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double a, double b);
double sqrt(double a);

// Main function
int main() {
    double num1, num2;
    char operation;

    printf("Enter the first number: ");
    scanf("%lf", &num1);
    printf("Enter the second number: ");
    scanf("%lf", &num2);
    printf("Enter the operation (+, -, *, /, ^): ");
    scanf(" %c", &operation);

    switch(operation) {
        case '+':
            printf("%.2lf + %.2lf = %.2lf\n", num1, num2, add(num1, num2));
            break;
        case '-':
            printf("%.2lf - %.2lf = %.2lf\n", num1, num2, subtract(num1, num2));
            break;
        case '*':
            printf("%.2lf * %.2lf = %.2lf\n", num1, num2, multiply(num1, num2));
            break;
        case '/':
            if(num2 == 0) {
                printf("Cannot divide by zero.\n");
            } else {
                printf("%.2lf / %.2lf = %.2lf\n", num1, num2, divide(num1, num2));
            }
            break;
        case '^':
            printf("%.2lf ^ %.2lf = %.2lf\n", num1, num2, power(num1, num2));
            break;
        default:
            printf("Invalid operation.\n");
            break;
    }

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
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

double sqrt(double a) {
    return sqrt(a);
}