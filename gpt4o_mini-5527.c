//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void showMenu();
void add();
void subtract();
void multiply();
void divide();
void power();
void modulus();
void squareRoot();
void clearBuffer();

int main() {
    int choice;

    printf("Welcome to the Energetic Scientific Calculator!\n");
    printf("Let’s dive into a world of calculations!\n");

    do {
        showMenu();
        printf("Enter your choice (1-8 or 0 to exit): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                add();
                break;
            case 2:
                subtract();
                break;
            case 3:
                multiply();
                break;
            case 4:
                divide();
                break;
            case 5:
                power();
                break;
            case 6:
                modulus();
                break;
            case 7:
                squareRoot();
                break;
            case 0:
                printf("Thank you for using the Energetic Scientific Calculator! Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again!\n");
        }

    } while (choice != 0);

    return 0;
}

void showMenu() {
    printf("\n========MENU========\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Power\n");
    printf("6. Modulus\n");
    printf("7. Square Root\n");
    printf("0. Exit\n");
    printf("=====================\n");
}

void add() {
    double num1, num2;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf + %.2lf = %.2lf\n", num1, num2, num1 + num2);
}

void subtract() {
    double num1, num2;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf - %.2lf = %.2lf\n", num1, num2, num1 - num2);
}

void multiply() {
    double num1, num2;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf * %.2lf = %.2lf\n", num1, num2, num1 * num2);
}

void divide() {
    double num1, num2;
    printf("Enter two numbers to divide: ");
    scanf("%lf %lf", &num1, &num2);
    if (num2 == 0) {
        printf("Division by zero is not allowed!\n");
    } else {
        printf("Result: %.2lf / %.2lf = %.2lf\n", num1, num2, num1 / num2);
    }
}

void power() {
    double base, exp;
    printf("Enter the base and exponent: ");
    scanf("%lf %lf", &base, &exp);
    printf("Result: %.2lf ^ %.2lf = %.2lf\n", base, exp, pow(base, exp));
}

void modulus() {
    int num1, num2;
    printf("Enter two integers to find modulus: ");
    scanf("%d %d", &num1, &num2);
    if (num2 == 0) {
        printf("Modulus by zero is not allowed!\n");
    } else {
        printf("Result: %d %% %d = %d\n", num1, num2, num1 % num2);
    }
}

void squareRoot() {
    double num;
    printf("Enter a number to find its square root: ");
    scanf("%lf", &num);
    if (num < 0) {
        printf("Square root of negative numbers is not allowed!\n");
    } else {
        printf("Result: sqrt(%.2lf) = %.2lf\n", num, sqrt(num));
    }
}

void clearBuffer() {
    while (getchar() != '\n'); // clears the input buffer
}