//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void greet();
void display_menu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double square_root(double value);
double logarithm(double value);
double sinus(double angle);
double cosinus(double angle);
double tangens(double angle);

int main() {
    double num1, num2, result;
    int choice;

    greet();
    
    while (1) {
        display_menu();
        printf("Choose an operation (1-8, or 0 to exit): ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        if (choice < 1 || choice > 8) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter the first number: ");
        scanf("%lf", &num1);

        if (choice >= 1 && choice <= 4) {
            printf("Enter the second number: ");
            scanf("%lf", &num2);
        }

        switch (choice) {
            case 1:
                result = add(num1, num2);
                printf("Result: %.2lf + %.2lf = %.2lf\n", num1, num2, result);
                break;
            case 2:
                result = subtract(num1, num2);
                printf("Result: %.2lf - %.2lf = %.2lf\n", num1, num2, result);
                break;
            case 3:
                result = multiply(num1, num2);
                printf("Result: %.2lf * %.2lf = %.2lf\n", num1, num2, result);
                break;
            case 4:
                if (num2 != 0) {
                    result = divide(num1, num2);
                    printf("Result: %.2lf / %.2lf = %.2lf\n", num1, num2, result);
                } else {
                    printf("Error: Division by zero\n");
                }
                break;
            case 5:
                result = power(num1, num2);
                printf("Result: %.2lf ^ %.2lf = %.2lf\n", num1, num2, result);
                break;
            case 6:
                result = square_root(num1);
                printf("Result: sqrt(%.2lf) = %.2lf\n", num1, result);
                break;
            case 7:
                result = logarithm(num1);
                printf("Result: log(%.2lf) = %.2lf\n", num1, result);
                break;
            case 8:
                result = sinus(num1);
                printf("Result: sin(%.2lf degrees) = %.2lf\n", num1, result);
                break;
        }
    }
    
    return 0;
}

void greet() {
    printf("Welcome to the C Scientific Calculator!\n");
    printf("Perform basic and advanced mathematical operations.\n");
}

void display_menu() {
    printf("\nAvailable operations:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Logarithm (base e)\n");
    printf("8. Sinus (degrees)\n");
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
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double square_root(double value) {
    return sqrt(value);
}

double logarithm(double value) {
    if (value > 0) {
        return log(value);
    } else {
        printf("Error: Logarithm of non-positive value\n");
        return -1;
    }
}

double sinus(double angle) {
    return sin(angle * M_PI / 180); // Convert degrees to radians
}

double cosinus(double angle) {
    return cos(angle * M_PI / 180);
}

double tangens(double angle) {
    return tan(angle * M_PI / 180);
}