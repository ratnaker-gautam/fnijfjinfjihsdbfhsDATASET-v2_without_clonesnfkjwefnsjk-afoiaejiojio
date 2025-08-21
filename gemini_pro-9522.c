//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int num) {
    if (num == 0 || num == 1) {
        return 1;
    } else {
        return num * factorial(num - 1);
    }
}

// Function to calculate the power of a number
double power(double base, int exponent) {
    if (exponent == 0) {
        return 1;
    } else if (exponent > 0) {
        return base * power(base, exponent - 1);
    } else {
        return 1 / power(base, -exponent);
    }
}

// Function to calculate the logarithm of a number
double logarithm(double base, double num) {
    if (num <= 0) {
        printf("Error: The number must be positive.\n");
        return NAN;
    } else if (base <= 0) {
        printf("Error: The base must be positive.\n");
        return NAN;
    } else {
        return log(num) / log(base);
    }
}

// Function to calculate the trigonometric sine of an angle
double sine(double angle) {
    return sin(angle);
}

// Function to calculate the trigonometric cosine of an angle
double cosine(double angle) {
    return cos(angle);
}

// Function to calculate the trigonometric tangent of an angle
double tangent(double angle) {
    return tan(angle);
}

// Function to calculate the inverse trigonometric sine of a number
double arcsine(double num) {
    if (num < -1 || num > 1) {
        printf("Error: The number must be between -1 and 1.\n");
        return NAN;
    } else {
        return asin(num);
    }
}

// Function to calculate the inverse trigonometric cosine of a number
double arccosine(double num) {
    if (num < -1 || num > 1) {
        printf("Error: The number must be between -1 and 1.\n");
        return NAN;
    } else {
        return acos(num);
    }
}

// Function to calculate the inverse trigonometric tangent of a number
double arctangent(double num) {
    return atan(num);
}

// Main function
int main() {
    // Declare variables
    int choice;
    double num1, num2;

    // Display the menu
    printf("Scientific Calculator\n");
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

    // Perform the calculation based on the user's choice
    switch (choice) {
        case 1:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("The factorial of %.2lf is %d.\n", num1, factorial((int) num1));
            break;
        case 2:
            printf("Enter a base: ");
            scanf("%lf", &num1);
            printf("Enter an exponent: ");
            scanf("%lf", &num2);
            printf("%.2lf raised to the power of %.2lf is %.2lf.\n", num1, num2, power(num1, (int) num2));
            break;
        case 3:
            printf("Enter a base: ");
            scanf("%lf", &num1);
            printf("Enter a number: ");
            scanf("%lf", &num2);
            printf("The logarithm of %.2lf to the base %.2lf is %.2lf.\n", num2, num1, logarithm(num1, num2));
            break;
        case 4:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            printf("The sine of %.2lf degrees is %.2lf.\n", num1, sine(num1 * M_PI / 180));
            break;
        case 5:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            printf("The cosine of %.2lf degrees is %.2lf.\n", num1, cosine(num1 * M_PI / 180));
            break;
        case 6:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            printf("The tangent of %.2lf degrees is %.2lf.\n", num1, tangent(num1 * M_PI / 180));
            break;
        case 7:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("The arcsine of %.2lf is %.2lf degrees.\n", num1, arcsine(num1) * 180 / M_PI);
            break;
        case 8:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("The arccosine of %.2lf is %.2lf degrees.\n", num1, arccosine(num1) * 180 / M_PI);
            break;
        case 9:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("The arctangent of %.2lf is %.2lf degrees.\n", num1, arctangent(num1) * 180 / M_PI);
            break;
        case 10:
            printf("Exiting the calculator.\n");
            break;
        default:
            printf("Invalid choice. Please enter a number between 1 and 10.\n");
    }

    return 0;
}