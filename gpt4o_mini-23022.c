//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
void performAddition();
void performSubtraction();
void performMultiplication();
void performDivision();
void performExponentiation();
void clearInputBuffer();

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Enter your choice (1-6, 7 to Exit): ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                performAddition();
                break;
            case 2:
                performSubtraction();
                break;
            case 3:
                performMultiplication();
                break;
            case 4:
                performDivision();
                break;
            case 5:
                performExponentiation();
                break;
            case 6:
                printf("Thank you for using the arithmetic program! Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }

        printf("\n");
    }

    return 0;
}

void displayMenu() {
    printf("********** Arithmetic Operations Menu **********\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Clear Screen (optional)\n");
    printf("7. Exit\n");
    printf("***********************************************\n");
}

void performAddition() {
    double a, b, result;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    result = a + b;
    printf("Result: %.2lf + %.2lf = %.2lf\n", a, b, result);
}

void performSubtraction() {
    double a, b, result;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &a, &b);
    result = a - b;
    printf("Result: %.2lf - %.2lf = %.2lf\n", a, b, result);
}

void performMultiplication() {
    double a, b, result;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    result = a * b;
    printf("Result: %.2lf * %.2lf = %.2lf\n", a, b, result);
}

void performDivision() {
    double a, b, result;
    printf("Enter two numbers to divide (numerator denominator): ");
    scanf("%lf %lf", &a, &b);
    
    if(b != 0) {
        result = a / b;
        printf("Result: %.2lf / %.2lf = %.2lf\n", a, b, result);
    } else {
        printf("Error: Division by zero is not allowed!\n");
    }
}

void performExponentiation() {
    double base, exponent, result;
    printf("Enter the base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    result = pow(base, exponent);
    printf("Result: %.2lf ^ %.2lf = %.2lf\n", base, exponent, result);
}

void clearInputBuffer() {
    while (getchar() != '\n');
}