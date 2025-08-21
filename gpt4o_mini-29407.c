//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
    if (b != 0) {
        printf("Result: %.2f\n", a / b);
    } else {
        printf("Error: Division by zero.\n");
    }
}

void power(double base, double exponent) {
    printf("Result: %.2f\n", pow(base, exponent));
}

void square_root(double a) {
    if (a >= 0) {
        printf("Result: %.2f\n", sqrt(a));
    } else {
        printf("Error: Negative input for square root.\n");
    }
}

void modulus(int a, int b) {
    if (b != 0) {
        printf("Result: %d\n", a % b);
    } else {
        printf("Error: Division by zero.\n");
    }
}

void display_menu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (√)\n");
    printf("7. Modulus (%%)\n");
    printf("8. Exit\n");
}

int main() {
    int choice;
    double num1, num2;

    while (1) {
        display_menu();
        printf("Select an operation (1-8): ");
        scanf("%d", &choice);

        if (choice == 8) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                add(num1, num2);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                subtract(num1, num2);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                multiply(num1, num2);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                divide(num1, num2);
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                power(num1, num2);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                square_root(num1);
                break;
            case 7:
                {
                    int intNum1, intNum2;
                    printf("Enter two integers: ");
                    scanf("%d %d", &intNum1, &intNum2);
                    modulus(intNum1, intNum2);
                }
                break;
            default:
                printf("Invalid option. Please select again.\n");
        }
    }
    
    return 0;
}