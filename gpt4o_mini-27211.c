//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: minimalist
#include <stdio.h>
#include <math.h>

#define MAX_INPUT 100

void display_menu() {
    printf("\n=== Simple Scientific Calculator ===");
    printf("\n1. Addition (+)");
    printf("\n2. Subtraction (-)");
    printf("\n3. Multiplication (*)");
    printf("\n4. Division (/)");
    printf("\n5. Power (^) ");
    printf("\n6. Square Root (sqrt)");
    printf("\n7. Logarithm (log)");
    printf("\n8. Exit");
    printf("\n====================================\n");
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
    if (b != 0) {
        return a / b;
    } else {
        printf("Error! Division by zero.\n");
        return NAN; // Not a Number
    }
}

double power(double a, double b) {
    return pow(a, b);
}

double square_root(double a) {
    if (a >= 0) {
        return sqrt(a);
    } else {
        printf("Error! Square root of negative number.\n");
        return NAN; // Not a Number
    }
}

double logarithm(double a) {
    if (a > 0) {
        return log(a);
    } else {
        printf("Error! Logarithm of non-positive number.\n");
        return NAN; // Not a Number
    }
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        display_menu();
        printf("Select operation: ");
        scanf("%d", &choice);

        if (choice == 8) {
            printf("Exiting the calculator. Bye!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = divide(num1, num2);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = square_root(num1);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 7:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}