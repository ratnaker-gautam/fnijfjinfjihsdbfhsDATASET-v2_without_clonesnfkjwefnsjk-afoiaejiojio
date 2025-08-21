//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void display_menu() {
    printf("\nWelcome to the Lively C Scientific Calculator!\n");
    printf("=============================================\n");
    printf("Please choose an operation:\n");
    printf("1. Addition (a + b)\n");
    printf("2. Subtraction (a - b)\n");
    printf("3. Multiplication (a * b)\n");
    printf("4. Division (a / b)\n");
    printf("5. Power (a ^ b)\n");
    printf("6. Square Root (sqrt a)\n");
    printf("7. Sin (sin a)\n");
    printf("8. Cos (cos a)\n");
    printf("9. Tan (tan a)\n");
    printf("10. Logarithm (log a)\n");
    printf("11. Exit\n");
    printf("=============================================\n");
}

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
    if (b == 0) {
        printf("Error: Division by zero!\n");
        return NAN; // Not a number
    }
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

double square_root(double a) {
    return sqrt(a);
}

double sine(double a) {
    return sin(a);
}

double cosine(double a) {
    return cos(a);
}

double tangent(double a) {
    return tan(a);
}

double logarithm(double a) {
    if (a <= 0) {
        printf("Error: Logarithm of non-positive number!\n");
        return NAN; // Not a number
    }
    return log(a);
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        display_menu();
        printf("Enter your choice (1-11): ");
        scanf("%d", &choice);
        
        if (choice == 11) {
            printf("Thank you for using the Lively C Scientific Calculator! Goodbye!\n");
            break;
        }

        if (choice >= 1 && choice <= 10) {
            if (choice >= 1 && choice <= 4) {
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
            } else {
                printf("Enter one number: ");
                scanf("%lf", &num1);
            }
        }

        switch (choice) {
            case 1:
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2:
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3:
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4:
                result = divide(num1, num2);
                if (!isnan(result)) printf("Result: %.2lf\n", result);
                break;
            case 5:
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                result = square_root(num1);
                if (!isnan(result)) printf("Result: %.2lf\n", result);
                break;
            case 7:
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                result = logarithm(num1);
                if (!isnan(result)) printf("Result: %.2lf\n", result);
                break;
            default:
                printf("Invalid choice! Please select again.\n");
                break;
        }
    }

    return 0;
}