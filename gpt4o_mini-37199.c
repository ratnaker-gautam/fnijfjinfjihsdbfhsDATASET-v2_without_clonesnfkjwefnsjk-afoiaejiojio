//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void printMenu() {
    printf("\n------- Scientific Calculator -------\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square Root\n");
    printf("7. Trigonometric Functions (sin, cos, tan)\n");
    printf("8. Logarithm\n");
    printf("9. Exit\n");
    printf("------------------------------------\n");
    printf("Select an operation: ");
}

void add(double a, double b) {
    printf("Result: %.2f\n", a + b);
}

void subtract(double a, double b) {
    printf("Result: %.2f\n", a - b);
}

void multiply(double a, double b) {
    printf("Result: %.2f\n", a * b);
}

void divide(double a, double b) {
    if (b == 0) {
        printf("Error: Division by zero!\n");
    } else {
        printf("Result: %.2f\n", a / b);
    }
}

void exponentiate(double base, double exp) {
    printf("Result: %.2f\n", pow(base, exp));
}

void squareRoot(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root!\n");
    } else {
        printf("Result: %.2f\n", sqrt(a));
    }
}

void trigonometricFunctions(int choice, double angle) {
    double radians = angle * (M_PI / 180);  // Convert degrees to radians
    switch (choice) {
        case 1:  // sin
            printf("Result: %.2f\n", sin(radians));
            break;
        case 2:  // cos
            printf("Result: %.2f\n", cos(radians));
            break;
        case 3:  // tan
            if (cos(radians) == 0) {
                printf("Error: Undefined (tan of angle makes division by zero)\n");
            } else {
                printf("Result: %.2f\n", tan(radians));
            }
            break;
        default:
            printf("Error: Invalid selection for trigonometric function.\n");
    }
}

void logarithm(double a) {
    if (a <= 0) {
        printf("Error: Logarithm of non-positive number!\n");
    } else {
        printf("Result: %.2f\n", log(a));
    }
}

int main() {
    int choice, trigChoice;
    double num1, num2;

    while (1) {
        printMenu();
        scanf("%d", &choice);

        if (choice == 9) {
            printf("Exiting calculator. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1: // Addition
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                add(num1, num2);
                break;
            case 2: // Subtraction
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                subtract(num1, num2);
                break;
            case 3: // Multiplication
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                multiply(num1, num2);
                break;
            case 4: // Division
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                divide(num1, num2);
                break;
            case 5: // Exponentiation
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                exponentiate(num1, num2);
                break;
            case 6: // Square Root
                printf("Enter number: ");
                scanf("%lf", &num1);
                squareRoot(num1);
                break;
            case 7: // Trigonometric Functions
                printf("Select: 1=sine, 2=cosine, 3=tangent: ");
                scanf("%d", &trigChoice);
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                trigonometricFunctions(trigChoice, num1);
                break;
            case 8: // Logarithm
                printf("Enter number: ");
                scanf("%lf", &num1);
                logarithm(num1);
                break;
            default:
                printf("Error: Invalid choice! Please try again.\n");
        }
    }

    return 0;
}