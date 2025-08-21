//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to perform addition
double add(double num1, double num2) {
    return num1 + num2;
}

// Function to perform subtraction
double subtract(double num1, double num2) {
    return num1 - num2;
}

// Function to perform multiplication
double multiply(double num1, double num2) {
    return num1 * num2;
}

// Function to perform division
double divide(double num1, double num2) {
    if (num2 == 0) {
        printf("Error: Division by 0 is undefined.\n");
        return NAN;
    }
    return num1 / num2;
}

// Function to calculate the square root
double sqrt(double num) {
    if (num < 0) {
        printf("Error: Square root of a negative number is undefined.\n");
        return NAN;
    }
    return sqrt(num);
}

// Function to calculate the power
double power(double base, double exponent) {
    return pow(base, exponent);
}

// Function to calculate the natural logarithm
double ln(double num) {
    if (num <= 0) {
        printf("Error: Natural logarithm of a non-positive number is undefined.\n");
        return NAN;
    }
    return log(num);
}

// Function to calculate the base-10 logarithm
double log10(double num) {
    if (num <= 0) {
        printf("Error: Base-10 logarithm of a non-positive number is undefined.\n");
        return NAN;
    }
    return log10(num);
}

// Function to calculate the trigonometric sine
double sin(double angle) {
    return sin(angle);
}

// Function to calculate the trigonometric cosine
double cos(double angle) {
    return cos(angle);
}

// Function to calculate the trigonometric tangent
double tan(double angle) {
    if (cos(angle) == 0) {
        printf("Error: Tangent of a right angle is undefined.\n");
        return NAN;
    }
    return tan(angle);
}

// Main function
int main() {
    // Declare variables
    double num1, num2;
    char operator;

    // Get user input
    printf("Enter the first number: ");
    scanf("%lf", &num1);
    printf("Enter the second number: ");
    scanf("%lf", &num2);
    printf("Enter the operator (+,-,*,/,sqrt,pow,ln,log10,sin,cos,tan): ");
    scanf(" %c", &operator); // Note the space before %c to consume the newline character

    // Perform the operation based on the user input
    double result;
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
        case 's':
        case 'S':
            result = sqrt(num1);
            break;
        case 'p':
        case 'P':
            result = power(num1, num2);
            break;
        case 'l':
        case 'L':
            result = ln(num1);
            break;
        case 'g':
        case 'G':
            result = log10(num1);
            break;
        case 'i':
        case 'I':
            result = sin(num1);
            break;
        case 'o':
        case 'O':
            result = cos(num1);
            break;
        case 't':
        case 'T':
            result = tan(num1);
            break;
        default:
            printf("Error: Invalid operator.\n");
            return 1;
    }

    // Print the result
    printf("Result: %f\n", result);

    return 0;
}