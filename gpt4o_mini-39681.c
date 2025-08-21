//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: scientific
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("Scientific Calculator\n");
    printf("Select an operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Square (x²)\n");
    printf("6. Square Root (√x)\n");
    printf("7. Power (x^y)\n");
    printf("8. Exit\n");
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
    if(b == 0) {
        printf("Error: Division by zero\n");
        return 0; // or some error code
    }
    return a / b;
}

double square(double a) {
    return a * a;
}

double squareRoot(double a) {
    if(a < 0) {
        printf("Error: Square root of negative number\n");
        return 0; // or some error code
    }
    return sqrt(a);
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        displayMenu();
        printf("Enter your choice (1-8): ");
        scanf("%d", &choice);

        if (choice == 8) {
            printf("Exiting the calculator. Goodbye!\n");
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
                if (num2 != 0) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 5:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = square(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = squareRoot(num1);
                if (num1 >= 0) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 7:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            default:
                printf("Invalid choice. Please select a valid operation (1-8).\n");
                break;
        }

        printf("\n");
    }

    return 0;
}