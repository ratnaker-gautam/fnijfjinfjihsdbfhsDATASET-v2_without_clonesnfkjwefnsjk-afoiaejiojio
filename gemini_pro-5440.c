//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: relaxed
#include <stdio.h>
#include <math.h>

int main() {
    // Function prototypes
    double add(double, double);
    double subtract(double, double);
    double multiply(double, double);
    double divide(double, double);
    double power(double, double);
    double factorial(double);
    double modulus(double, double);

    // Variable declarations
    double num1, num2;
    char op;
    double result;

    // Get the operands and operator from the user
    printf("Enter the first number: ");
    scanf("%lf", &num1);
    printf("Enter the second number: ");
    scanf("%lf", &num2);
    printf("Enter the operator (+, -, *, /, ^, !, %%): ");
    scanf(" %c", &op);

    // Perform the calculation
    switch (op) {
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
        case '!':
            result = factorial(num1);
            break;
        case '%':
            result = modulus(num1, num2);
            break;
        default:
            printf("Invalid operator");
            break;
    }

    // Display the result
    printf("The result is: %lf\n", result);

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

double factorial(double num) {
    double factorial = 1;
    for (double i = 1; i <= num; i++) {
        factorial *= i;
    }
    return factorial;
}

double modulus(double num1, double num2) {
    return fmod(num1, num2);
}