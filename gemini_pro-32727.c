//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <math.h>

int main() {
    // Define the functions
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

    double sin(double a) {
        return sin(a);
    }

    double cos(double a) {
        return cos(a);
    }

    double tan(double a) {
        return tan(a);
    }

    double asin(double a) {
        return asin(a);
    }

    double acos(double a) {
        return acos(a);
    }

    double atan(double a) {
        return atan(a);
    }

    // Get the input from the user
    printf("Enter the first number: ");
    double a;
    scanf("%lf", &a);

    printf("Enter the second number: ");
    double b;
    scanf("%lf", &b);

    // Get the operation from the user
    printf("Enter the operation (+, -, *, /, ^, sqrt, sin, cos, tan, asin, acos, atan): ");
    char op;
    scanf(" %c", &op);

    // Perform the operation
    double result;
    switch (op) {
        case '+':
            result = add(a, b);
            break;
        case '-':
            result = subtract(a, b);
            break;
        case '*':
            result = multiply(a, b);
            break;
        case '/':
            result = divide(a, b);
            break;
        case '^':
            result = power(a, b);
            break;
        case 's':
            result = sqrt(a);
            break;
        case 'i':
            result = sin(a);
            break;
        case 'c':
            result = cos(a);
            break;
        case 't':
            result = tan(a);
            break;
        case 'a':
            result = asin(a);
            break;
        case 'o':
            result = acos(a);
            break;
        case 'n':
            result = atan(a);
            break;
        default:
            printf("Invalid operator\n");
            return 1;
    }

    // Print the result
    printf("The result is: %lf\n", result);

    return 0;
}