//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function prototypes
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double a, double b);
double square_root(double a);

int main() {
    char input[100];
    double num1, num2, result;

    // Prompt user for input
    printf("Enter an expression (e.g. 3 + 5): ");
    fgets(input, 100, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Split input string into two numbers
    char *token = strtok(input, " ");
    num1 = atof(token);
    token = strtok(NULL, " ");
    num2 = atof(token);

    // Perform calculation based on operator in input string
    switch (*input) {
        case '+':
            result = add(num1, num2);
            break;
        case '-':
            result = subtract(num1, num2);
            break;
        case '*':
            result = multiply(num1, num2);
            break;
        case '/':
            result = divide(num1, num2);
            break;
        case '^':
            result = power(num1, num2);
            break;
        default:
            printf("Invalid operator.\n");
            return 1;
    }

    // Print result
    printf("Result: %.2f\n", result);

    return 0;
}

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
    if (b == 0) {
        printf("Error: Division by zero.\n");
        return 0;
    }
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

double square_root(double a) {
    return sqrt(a);
}