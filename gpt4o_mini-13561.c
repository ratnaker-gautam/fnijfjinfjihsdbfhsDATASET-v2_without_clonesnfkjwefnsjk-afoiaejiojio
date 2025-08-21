//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\nScientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm\n");
    printf("11. Exit\n");
    printf("Select an operation: ");
}

void performCalculation(int choice) {
    double num1, num2, result;

    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 + num2;
            printf("%.2lf + %.2lf = %.2lf\n", num1, num2, result);
            break;

        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 - num2;
            printf("%.2lf - %.2lf = %.2lf\n", num1, num2, result);
            break;

        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 * num2;
            printf("%.2lf * %.2lf = %.2lf\n", num1, num2, result);
            break;

        case 4:
            printf("Enter two numbers (dividend and divisor): ");
            scanf("%lf %lf", &num1, &num2);
            if (num2 != 0) {
                result = num1 / num2;
                printf("%.2lf / %.2lf = %.2lf\n", num1, num2, result);
            } else {
                printf("Error: Division by zero is undefined.\n");
            }
            break;

        case 5:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            if (num1 >= 0) {
                result = sqrt(num1);
                printf("sqrt(%.2lf) = %.2lf\n", num1, result);
            } else {
                printf("Error: Square root of negative number is undefined.\n");
            }
            break;

        case 6:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &num1, &num2);
            result = pow(num1, num2);
            printf("%.2lf ^ %.2lf = %.2lf\n", num1, num2, result);
            break;

        case 7:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = sin(num1 * M_PI / 180);
            printf("sin(%.2lf) = %.2lf\n", num1, result);
            break;

        case 8:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = cos(num1 * M_PI / 180);
            printf("cos(%.2lf) = %.2lf\n", num1, result);
            break;

        case 9:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = tan(num1 * M_PI / 180);
            printf("tan(%.2lf) = %.2lf\n", num1, result);
            break;

        case 10:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            if (num1 > 0) {
                result = log(num1);
                printf("log(%.2lf) = %.2lf\n", num1, result);
            } else {
                printf("Error: Logarithm of non-positive number is undefined.\n");
            }
            break;

        case 11:
            printf("Exiting the calculator. Goodbye!\n");
            exit(0);

        default:
            printf("Invalid choice! Please select a valid operation.\n");
    }
}

int main() {
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        performCalculation(choice);
    }

    return 0;
}