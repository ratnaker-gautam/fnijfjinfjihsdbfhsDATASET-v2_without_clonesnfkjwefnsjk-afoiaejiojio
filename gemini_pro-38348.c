//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scalable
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
    } else {
        return x * power(x, n - 1);
    }
}

// Function to calculate the logarithm of a number
double logarithm(double x, double base) {
    if (x <= 0) {
        return -1;
    } else {
        return log(x) / log(base);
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

// Main function
int main() {
    // Create a menu of options for the user
    printf("Welcome to the scientific calculator!\n");
    printf("Please select an option:\n");
    printf("1. Factorial\n");
    printf("2. Power\n");
    printf("3. Logarithm\n");
    printf("4. Sine\n");
    printf("5. Cosine\n");
    printf("6. Tangent\n");
    printf("7. Quit\n");

    // Get the user's input
    int option;
    scanf("%d", &option);

    // Perform the selected operation
    double result;
    switch (option) {
        case 1:
            printf("Enter a number: ");
            int n;
            scanf("%d", &n);
            result = factorial(n);
            printf("The factorial of %d is %d\n", n, result);
            break;
        case 2:
            printf("Enter a number: ");
            double x;
            scanf("%lf", &x);
            printf("Enter a power: ");
            int p;
            scanf("%d", &p);
            result = power(x, p);
            printf("The result is %lf\n", result);
            break;
        case 3:
            printf("Enter a number: ");
            double num;
            scanf("%lf", &num);
            printf("Enter a base: ");
            double base;
            scanf("%lf", &base);
            result = logarithm(num, base);
            printf("The result is %lf\n", result);
            break;
        case 4:
            printf("Enter an angle in degrees: ");
            double angle;
            scanf("%lf", &angle);
            result = sine(angle);
            printf("The sine of %lf degrees is %lf\n", angle, result);
            break;
        case 5:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &angle);
            result = cosine(angle);
            printf("The cosine of %lf degrees is %lf\n", angle, result);
            break;
        case 6:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &angle);
            result = tangent(angle);
            printf("The tangent of %lf degrees is %lf\n", angle, result);
            break;
        case 7:
            printf("Quitting the calculator\n");
            break;
        default:
            printf("Invalid option\n");
    }

    return 0;
}