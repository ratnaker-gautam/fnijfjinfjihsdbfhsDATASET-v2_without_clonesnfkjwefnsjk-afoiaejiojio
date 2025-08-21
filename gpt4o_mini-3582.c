//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\nWelcome to the Scientific Calculator!\n");
    printf("======================================\n");
    printf(" 1. Addition (+)\n");
    printf(" 2. Subtraction (-)\n");
    printf(" 3. Multiplication (*)\n");
    printf(" 4. Division (/)\n");
    printf(" 5. Power (^)\n");
    printf(" 6. Square Root (√)\n");
    printf(" 7. Trigonometric Functions\n");
    printf(" 8. Logarithm\n");
    printf(" 9. Exit\n");
    printf("======================================\n");
    printf("Please select an option (1-9): ");
}

void performArithmetic() {
    double num1, num2, result;
    char operator;

    printf("\nEnter first number: ");
    scanf("%lf", &num1);
    printf("Enter operator (+, -, *, /): ");
    scanf(" %c", &operator);
    printf("Enter second number: ");
    scanf("%lf", &num2);

    switch (operator) {
        case '+':
            result = num1 + num2;
            printf("Result: %.2lf\n", result);
            break;
        case '-':
            result = num1 - num2;
            printf("Result: %.2lf\n", result);
            break;
        case '*':
            result = num1 * num2;
            printf("Result: %.2lf\n", result);
            break;
        case '/':
            if (num2 != 0) {
                result = num1 / num2;
                printf("Result: %.2lf\n", result);
            } else {
                printf("Error: Division by zero!\n");
            }
            break;
        default:
            printf("Invalid operator!\n");
            break;
    }
}

void performPower() {
    double base, exponent, result;

    printf("\nEnter the base: ");
    scanf("%lf", &base);
    printf("Enter the exponent: ");
    scanf("%lf", &exponent);
    
    result = pow(base, exponent);
    printf("Result: %.2lf\n", result);
}

void performSquareRoot() {
    double number, result;

    printf("\nEnter the number: ");
    scanf("%lf", &number);
    
    if (number < 0) {
        printf("Error: Cannot compute the square root of a negative number!\n");
    } else {
        result = sqrt(number);
        printf("Result: %.2lf\n", result);
    }
}

void performTrigonometricFunctions() {
    double angle, result;
    int choice;

    printf("\nSelect the trigonometric function:\n");
    printf(" 1. Sine\n 2. Cosine\n 3. Tangent\n");
    printf("Choose (1-3): ");
    scanf("%d", &choice);
    printf("Enter the angle in degrees: ");
    scanf("%lf", &angle);
    // Convert angle to radians for math functions
    angle = angle * (M_PI / 180.0);

    switch (choice) {
        case 1:
            result = sin(angle);
            printf("sin(x): %.2lf\n", result);
            break;
        case 2:
            result = cos(angle);
            printf("cos(x): %.2lf\n", result);
            break;
        case 3:
            result = tan(angle);
            printf("tan(x): %.2lf\n", result);
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }
}

void performLogarithm() {
    double number, result;

    printf("\nEnter the number: ");
    scanf("%lf", &number);
    
    if (number <= 0) {
        printf("Error: Logarithm of non-positive number is undefined!\n");
    } else {
        result = log(number);
        printf("Natural log(ln): %.2lf\n", result);
        
        result = log10(number);
        printf("Log base 10: %.2lf\n", result);
    }
}

int main() {
    int option;

    while (1) {
        displayMenu();
        scanf("%d", &option);

        switch (option) {
            case 1: 
            case 2: 
            case 3: 
            case 4:
                performArithmetic();
                break;
            case 5:
                performPower();
                break;
            case 6:
                performSquareRoot();
                break;
            case 7:
                performTrigonometricFunctions();
                break;
            case 8:
                performLogarithm();
                break;
            case 9:
                printf("Thank you for using the Scientific Calculator! Goodbye!\n");
                return 0;
            default:
                printf("Invalid option! Please select again.\n");
                break;
        }
    }

    return 0;
}