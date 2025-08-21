//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
void performOperation(int choice);
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double squareRoot(double a);
double logarithm(double a);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Enter your choice (1-10) or 0 to exit: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        if (choice < 1 || choice > 10) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        performOperation(choice);
    }

    return 0;
}

void displayMenu() {
    printf("\n********** Scientific Calculator **********\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power (a^b)\n");
    printf("6. Square Root\n");
    printf("7. Logarithm (base 10)\n");
    printf("8. Sine (degrees)\n");
    printf("9. Cosine (degrees)\n");
    printf("10. Tangent (degrees)\n");
    printf("********************************************\n");
}

void performOperation(int choice) {
    double a, b, result;

    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = add(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = subtract(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = multiply(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            if (b != 0) {
                result = divide(a, b);
                printf("Result: %.2lf\n", result);
            } else {
                printf("Error: Division by zero!\n");
            }
            break;
        case 5:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &a, &b);
            result = power(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 6:
            printf("Enter a number: ");
            scanf("%lf", &a);
            if (a >= 0) {
                result = squareRoot(a);
                printf("Result: %.2lf\n", result);
            } else {
                printf("Error: Negative number for square root!\n");
            }
            break;
        case 7:
            printf("Enter a number: ");
            scanf("%lf", &a);
            if (a > 0) {
                result = logarithm(a);
                printf("Result: %.2lf\n", result);
            } else {
                printf("Error: Logarithm of non-positive number!\n");
            }
            break;
        case 8:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = sine(a);
            printf("Result: %.2lf\n", result);
            break;
        case 9:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = cosine(a);
            printf("Result: %.2lf\n", result);
            break;
        case 10:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = tangent(a);
            printf("Result: %.2lf\n", result);
            break;
        default:
            printf("Invalid operation!\n");
    }
}

// Arithmetic functions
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

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    return sqrt(a);
}

double logarithm(double a) {
    return log10(a);
}

double sine(double angle) {
    return sin(angle * M_PI / 180);
}

double cosine(double angle) {
    return cos(angle * M_PI / 180);
}

double tangent(double angle) {
    return tan(angle * M_PI / 180);
}