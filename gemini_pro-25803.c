//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <math.h>

// Romeo and Juliet style scientific calculator implementation

// Function prototypes
double add(double, double);
double subtract(double, double);
double multiply(double, double);
double divide(double, double);
double power(double, double);
double square_root(double);
double sine(double);
double cosine(double);
double tangent(double);

int main() {
    // Declare variables
    double num1, num2, result;
    char operator;

    // Get user input
    printf("Enter first number: ");
    scanf("%lf", &num1);
    printf("Enter operator (+, -, *, /, ^, sqrt, sin, cos, tan): ");
    scanf(" %c", &operator);
    printf("Enter second number: ");
    scanf("%lf", &num2);

    // Perform the calculation
    switch (operator) {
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
        case 's':
            result = square_root(num1);
            break;
        case 'i':
            result = sine(num1);
            break;
        case 'c':
            result = cosine(num1);
            break;
        case 't':
            result = tangent(num1);
            break;
        default:
            printf("Invalid operator");
            return 1;
    }

    // Print the result
    printf("Result: %lf\n", result);

    return 0;
}

// Function definitions
double add(double num1, double num2) {
    return num1 + num2;
}

double subtract(double num1, double num2) {
    return num1 - num2;
}

double multiply(double num1, double num2) {
    return num1 * num2;
}

double divide(double num1, double num2) {
    return num1 / num2;
}

double power(double num1, double num2) {
    return pow(num1, num2);
}

double square_root(double num1) {
    return sqrt(num1);
}

double sine(double num1) {
    return sin(num1);
}

double cosine(double num1) {
    return cos(num1);
}

double tangent(double num1) {
    return tan(num1);
}