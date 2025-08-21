//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the power of a number
double power(double x, int n) {
    if (n == 0) {
        return 1;
    } else if (n < 0) {
        return 1 / power(x, -n);
    } else {
        return x * power(x, n - 1);
    }
}

// Function to calculate the logarithm of a number
double logarithm(double x, double base) {
    if (x <= 0 || base <= 0 || base == 1) {
        printf("Error: Invalid input for logarithm function.\n");
        exit(1);
    }
    return log10(x) / log10(base);
}

// Function to calculate the trigonometric sine of an angle
double sine(double angle) {
    return sin(angle * M_PI / 180);
}

// Function to calculate the trigonometric cosine of an angle
double cosine(double angle) {
    return cos(angle * M_PI / 180);
}

// Function to calculate the trigonometric tangent of an angle
double tangent(double angle) {
    return tan(angle * M_PI / 180);
}

// Function to calculate the inverse trigonometric sine of a value
double arcsine(double x) {
    if (x < -1 || x > 1) {
        printf("Error: Invalid input for arcsine function.\n");
        exit(1);
    }
    return asin(x) * 180 / M_PI;
}

// Function to calculate the inverse trigonometric cosine of a value
double arccosine(double x) {
    if (x < -1 || x > 1) {
        printf("Error: Invalid input for arccosine function.\n");
        exit(1);
    }
    return acos(x) * 180 / M_PI;
}

// Function to calculate the inverse trigonometric tangent of a value
double arctangent(double x) {
    return atan(x) * 180 / M_PI;
}

// Main function
int main() {
    // Declare variables
    int choice;
    double num1, num2;
    double result;

    // Display the menu
    printf("Scientific Calculator\n");
    printf("--------------------\n");
    printf("1. Factorial\n");
    printf("2. Power\n");
    printf("3. Logarithm\n");
    printf("4. Sine\n");
    printf("5. Cosine\n");
    printf("6. Tangent\n");
    printf("7. Arcsine\n");
    printf("8. Arccosine\n");
    printf("9. Arctangent\n");
    printf("10. Exit\n");

    // Get the user's choice
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Perform the selected operation
    switch (choice) {
        case 1:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = factorial(num1);
            printf("The factorial of %lf is %lf.\n", num1, result);
            break;
        case 2:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("Enter a power: ");
            scanf("%lf", &num2);
            result = power(num1, num2);
            printf("%lf raised to the power of %lf is %lf.\n", num1, num2, result);
            break;
        case 3:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("Enter a base: ");
            scanf("%lf", &num2);
            result = logarithm(num1, num2);
            printf("The logarithm of %lf to the base %lf is %lf.\n", num1, num2, result);
            break;
        case 4:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = sine(num1);
            printf("The sine of %lf degrees is %lf.\n", num1, result);
            break;
        case 5:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = cosine(num1);
            printf("The cosine of %lf degrees is %lf.\n", num1, result);
            break;
        case 6:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = tangent(num1);
            printf("The tangent of %lf degrees is %lf.\n", num1, result);
            break;
        case 7:
            printf("Enter a value: ");
            scanf("%lf", &num1);
            result = arcsine(num1);
            printf("The arcsine of %lf is %lf degrees.\n", num1, result);
            break;
        case 8:
            printf("Enter a value: ");
            scanf("%lf", &num1);
            result = arccosine(num1);
            printf("The arccosine of %lf is %lf degrees.\n", num1, result);
            break;
        case 9:
            printf("Enter a value: ");
            scanf("%lf", &num1);
            result = arctangent(num1);
            printf("The arctangent of %lf is %lf degrees.\n", num1, result);
            break;
        case 10:
            printf("Exiting the calculator.\n");
            break;
        default:
            printf("Invalid choice. Please enter a number between 1 and 10.\n");
            break;
    }

    return 0;
}