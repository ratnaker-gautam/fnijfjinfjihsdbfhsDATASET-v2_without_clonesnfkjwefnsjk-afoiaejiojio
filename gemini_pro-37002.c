//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double a, double b);
double square_root(double a);
double sine(double a);
double cosine(double a);
double tangent(double a);
double inverse_sine(double a);
double inverse_cosine(double a);
double inverse_tangent(double a);

// Main function
int main() {
    // Declare variables
    double a, b;
    int choice;

    // Display the menu
    printf("Scientific Calculator\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Inverse Sine\n");
    printf("11. Inverse Cosine\n");
    printf("12. Inverse Tangent\n");
    printf("13. Exit\n");

    // Get the user's choice
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Perform the calculation
    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            printf("The sum is: %lf\n", add(a, b));
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            printf("The difference is: %lf\n", subtract(a, b));
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            printf("The product is: %lf\n", multiply(a, b));
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            printf("The quotient is: %lf\n", divide(a, b));
            break;
        case 5:
            printf("Enter a number and an exponent: ");
            scanf("%lf %lf", &a, &b);
            printf("The result is: %lf\n", power(a, b));
            break;
        case 6:
            printf("Enter a number: ");
            scanf("%lf", &a);
            printf("The square root is: %lf\n", square_root(a));
            break;
        case 7:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &a);
            printf("The sine is: %lf\n", sine(a));
            break;
        case 8:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &a);
            printf("The cosine is: %lf\n", cosine(a));
            break;
        case 9:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &a);
            printf("The tangent is: %lf\n", tangent(a));
            break;
        case 10:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &a);
            printf("The inverse sine is: %lf\n", inverse_sine(a));
            break;
        case 11:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &a);
            printf("The inverse cosine is: %lf\n", inverse_cosine(a));
            break;
        case 12:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &a);
            printf("The inverse tangent is: %lf\n", inverse_tangent(a));
            break;
        case 13:
            exit(0);
        default:
            printf("Invalid choice\n");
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

double square_root(double a) {
    return sqrt(a);
}

double sine(double a) {
    return sin(a * M_PI / 180);
}

double cosine(double a) {
    return cos(a * M_PI / 180);
}

double tangent(double a) {
    return tan(a * M_PI / 180);
}

double inverse_sine(double a) {
    return asin(a) * 180 / M_PI;
}

double inverse_cosine(double a) {
    return acos(a) * 180 / M_PI;
}

double inverse_tangent(double a) {
    return atan(a) * 180 / M_PI;
}