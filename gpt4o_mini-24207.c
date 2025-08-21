//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT_SIZE 100

void display_menu() {
    printf("========================================\n");
    printf("       Retro Scientific Calculator       \n");
    printf("========================================\n");
    printf("Select an option:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (×)\n");
    printf("4. Division (÷)\n");
    printf("5. Power (x^y)\n");
    printf("6. Square Root (√)\n");
    printf("7. Sine (sin)\n");
    printf("8. Cosine (cos)\n");
    printf("9. Tangent (tan)\n");
    printf("0. Exit\n");
    printf("========================================\n");
}

double perform_addition(double a, double b) {
    return a + b;
}

double perform_subtraction(double a, double b) {
    return a - b;
}

double perform_multiplication(double a, double b) {
    return a * b;
}

double perform_division(double a, double b) {
    if (b != 0) {
        return a / b;
    } else {
        printf("Error: Division by zero!\n");
        return 0;
    }
}

double perform_power(double base, double exponent) {
    return pow(base, exponent);
}

double perform_square_root(double value) {
    if (value >= 0) {
        return sqrt(value);
    } else {
        printf("Error: Negative input for square root!\n");
        return 0;
    }
}

double perform_sine(double value) {
    return sin(value);
}

double perform_cosine(double value) {
    return cos(value);
}

double perform_tangent(double value) {
    return tan(value);
}

int main() {
    int choice;
    double a, b, result;

    printf("Welcome to the Retro Scientific Calculator!\n");
    printf("Developed in retro style for your calculating needs.\n");

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the calculator. Thank you for using it!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = perform_addition(a, b);
                printf("Result: %.2lf + %.2lf = %.2lf\n", a, b, result);
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = perform_subtraction(a, b);
                printf("Result: %.2lf - %.2lf = %.2lf\n", a, b, result);
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = perform_multiplication(a, b);
                printf("Result: %.2lf * %.2lf = %.2lf\n", a, b, result);
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = perform_division(a, b);
                if (b != 0)
                    printf("Result: %.2lf / %.2lf = %.2lf\n", a, b, result);
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &a, &b);
                result = perform_power(a, b);
                printf("Result: %.2lf ^ %.2lf = %.2lf\n", a, b, result);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%lf", &a);
                result = perform_square_root(a);
                printf("Result: √%.2lf = %.2lf\n", a, result);
                break;

            case 7:
                printf("Enter an angle in radians: ");
                scanf("%lf", &a);
                result = perform_sine(a);
                printf("Result: sin(%.2lf) = %.2lf\n", a, result);
                break;

            case 8:
                printf("Enter an angle in radians: ");
                scanf("%lf", &a);
                result = perform_cosine(a);
                printf("Result: cos(%.2lf) = %.2lf\n", a, result);
                break;

            case 9:
                printf("Enter an angle in radians: ");
                scanf("%lf", &a);
                result = perform_tangent(a);
                printf("Result: tan(%.2lf) = %.2lf\n", a, result);
                break;

            default:
                printf("Invalid choice! Please select a valid option.\n");
                break;
        }
    }

    return 0;
}