//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n=== Scientific Calculator ===\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Sine (sin)\n");
    printf("6. Cosine (cos)\n");
    printf("7. Tangent (tan)\n");
    printf("8. Logarithm (log)\n");
    printf("9. Power (x^y)\n");
    printf("0. Exit\n");
    printf("============================\n");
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
        return NAN; // Not a Number
    }
    return a / b;
}

double sine(double angle) {
    return sin(angle);
}

double cosine(double angle) {
    return cos(angle);
}

double tangent(double angle) {
    return tan(angle);
}

double logarithm(double value) {
    if (value <= 0) {
        printf("Error: Logarithm of non-positive number!\n");
        return NAN; // Not a Number
    }
    return log(value);
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

void calculate(int choice) {
    double num1, num2;
    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", add(num1, num2));
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", subtract(num1, num2));
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", multiply(num1, num2));
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", divide(num1, num2));
            break;
        case 5:
            printf("Enter angle in radians: ");
            scanf("%lf", &num1);
            printf("Result: %.2lf\n", sine(num1));
            break;
        case 6:
            printf("Enter angle in radians: ");
            scanf("%lf", &num1);
            printf("Result: %.2lf\n", cosine(num1));
            break;
        case 7:
            printf("Enter angle in radians: ");
            scanf("%lf", &num1);
            printf("Result: %.2lf\n", tangent(num1));
            break;
        case 8:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("Result: %.2lf\n", logarithm(num1));
            break;
        case 9:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", power(num1, num2));
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }
}

int main() {
    int choice;
    do {
        displayMenu();
        printf("Select an operation (0 to exit): ");
        scanf("%d", &choice);
        if (choice != 0) {
            calculate(choice);
        }
    } while(choice != 0);
    
    printf("Thank you for using the Scientific Calculator!\n");
    return 0;
}