//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\n***** Welcome to the Scientific Calculator *****\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power (Base ^ Exponent)\n");
    printf("7. Exit\n");
    printf("***********************************************\n");
    printf("Choose an operation (1-7): ");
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
        printf("Error: Division by zero!\n");
        return NAN; // Return Not-A-Number for division by zero
    }
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Cannot take square root of a negative number!\n");
        return NAN;
    }
    return sqrt(a);
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

int main() {
    int choice;
    double num1, num2;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        if (choice == 7) {
            printf("Thank you for using the Scientific Calculator!\n");
            break;
        }

        switch (choice) {
            case 1: // Addition
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", add(num1, num2));
                break;

            case 2: // Subtraction
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;

            case 3: // Multiplication
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;

            case 4: // Division
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                double divisionResult = divide(num1, num2);
                if (!isnan(divisionResult)) {
                    printf("Result: %.2lf\n", divisionResult);
                }
                break;

            case 5: // Square Root
                printf("Enter a number: ");
                scanf("%lf", &num1);
                double sqrtResult = squareRoot(num1);
                if (!isnan(sqrtResult)) {
                    printf("Result: %.2lf\n", sqrtResult);
                }
                break;

            case 6: // Power
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;

            default:
                printf("Invalid choice! Please choose a valid operation (1-7).\n");
                break;
        }
    }

    return 0;
}