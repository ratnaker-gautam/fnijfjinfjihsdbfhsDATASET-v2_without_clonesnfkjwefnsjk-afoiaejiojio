//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm (base 10)\n");
    printf("11. Natural Logarithm\n");
    printf("0. Exit\n");
    printf("Select an operation: ");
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
    if (b != 0)
        return a / b;
    else {
        printf("Error: Division by zero!\n");
        return NAN; // Return Not-a-Number
    }
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a >= 0)
        return sqrt(a);
    else {
        printf("Error: Negative input for square root!\n");
        return NAN; // Return Not-a-Number
    }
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

double logarithm(double a) {
    if (a > 0)
        return log10(a);
    else {
        printf("Error: Logarithm of non-positive number!\n");
        return NAN; // Return Not-a-Number
    }
}

double naturalLog(double a) {
    if (a > 0)
        return log(a);
    else {
        printf("Error: Logarithm of non-positive number!\n");
        return NAN; // Return Not-a-Number
    }
}

int main() {
    int choice;
    double num1, num2;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting program...\n");
            break;
        }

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
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", squareRoot(num1));
                break;
            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", sine(num1));
                break;
            case 8:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", cosine(num1));
                break;
            case 9:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", tangent(num1));
                break;
            case 10:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", logarithm(num1));
                break;
            case 11:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", naturalLog(num1));
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}