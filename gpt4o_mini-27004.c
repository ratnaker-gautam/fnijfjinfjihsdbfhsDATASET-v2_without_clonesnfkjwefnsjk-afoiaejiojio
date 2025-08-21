//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu();
double add(double num1, double num2);
double subtract(double num1, double num2);
double multiply(double num1, double num2);
double divide(double num1, double num2);
double power(double base, double exponent);
double squareRoot(double num);
double sinFunction(double angle);
double cosFunction(double angle);
double tanFunction(double angle);
double logFunction(double num);
double naturalLog(double num);
double factorial(int n);

int main() {
    int choice;
    double num1, num2, result;
    int intNum;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                if (num2 == 0) {
                    printf("Error: Division by zero!\n");
                } else {
                    result = divide(num1, num2);
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 5:
                printf("Enter base: ");
                scanf("%lf", &num1);
                printf("Enter exponent: ");
                scanf("%lf", &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter number: ");
                scanf("%lf", &num1);
                if (num1 < 0) {
                    printf("Error: Negative input for square root!\n");
                } else {
                    result = squareRoot(num1);
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = sinFunction(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = cosFunction(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = tanFunction(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                printf("Enter number: ");
                scanf("%lf", &num1);
                if (num1 <= 0) {
                    printf("Error: Logarithm of non-positive number!\n");
                } else {
                    result = logFunction(num1);
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 11:
                printf("Enter number: ");
                scanf("%lf", &num1);
                if (num1 <= 0) {
                    printf("Error: Natural log of non-positive number!\n");
                } else {
                    result = naturalLog(num1);
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 12:
                printf("Enter a positive integer: ");
                scanf("%d", &intNum);
                if (intNum < 0) {
                    printf("Error: Factorial of a negative number!\n");
                } else {
                    result = factorial(intNum);
                    printf("Result: %.0lf\n", result);
                }
                break;
            case 13:
                printf("Exiting the calculator.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
        printf("\n");
    } while (choice != 13);

    return 0;
}

void displayMenu() {
    printf("Scientific Calculator Menu:\n");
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
    printf("11. Natural Logarithm (base e)\n");
    printf("12. Factorial\n");
    printf("13. Exit\n");
}

double add(double num1, double num2) {
    return num1 + num2;
}

double subtract(double num1, double num2) {
    return num1 - num2;
}

double multiply(double num1, double num2) {
    return num1 * num2;
}

double divide(double num1, double num2) {
    return num1 / num2;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double num) {
    return sqrt(num);
}

double sinFunction(double angle) {
    return sin(angle * M_PI / 180.0); // Convert to radians
}

double cosFunction(double angle) {
    return cos(angle * M_PI / 180.0); // Convert to radians
}

double tanFunction(double angle) {
    return tan(angle * M_PI / 180.0); // Convert to radians
}

double logFunction(double num) {
    return log10(num);
}

double naturalLog(double num) {
    return log(num);
}

double factorial(int n) {
    if (n == 0 || n == 1) return 1;
    return n * factorial(n - 1);
}