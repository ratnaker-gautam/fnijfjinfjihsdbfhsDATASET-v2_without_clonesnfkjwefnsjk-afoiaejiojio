//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n----- Scientific Calculator -----\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sin\n");
    printf("8. Cos\n");
    printf("9. Tan\n");
    printf("10. Log\n");
    printf("11. Exit\n");
    printf("--------------------------------\n");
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
        printf("Error! Division by zero.\n");
        return NAN; // Not-A-Number
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error! Negative value for square root.\n");
        return NAN; // Not-A-Number
    }
    return sqrt(a);
}

double mySin(double angle) {
    return sin(angle * (M_PI / 180)); // Convert angle to radians
}

double myCos(double angle) {
    return cos(angle * (M_PI / 180)); // Convert angle to radians
}

double myTan(double angle) {
    return tan(angle * (M_PI / 180)); // Convert angle to radians
}

double myLog(double a) {
    if (a <= 0) {
        printf("Error! Logarithm of non-positive number.\n");
        return NAN; // Not-A-Number
    }
    return log(a);
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        displayMenu();
        printf("Select an operation (1-11): ");
        scanf("%d", &choice);

        if (choice == 11) {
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
                result = squareRoot(num1);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 7:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                result = mySin(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                result = myCos(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                result = myTan(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = myLog(num1);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    
    return 0;
}