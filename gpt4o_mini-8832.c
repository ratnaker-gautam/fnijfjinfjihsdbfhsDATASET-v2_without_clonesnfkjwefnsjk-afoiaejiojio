//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void add();
void subtract();
void multiply();
void divide();
void power();
void square_root();
void display_menu();

int main() {
    int choice;
    while (1) {
        display_menu();
        printf("Enter your choice (0 to exit): ");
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
                square_root();
                break;
            case 0:
                printf("Exiting the calculator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void display_menu() {
    printf("\nScientific Calculator Menu:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("0. Exit\n");
}

void add() {
    double a, b;
    printf("Enter two numbers for addition: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a + b);
}

void subtract() {
    double a, b;
    printf("Enter two numbers for subtraction: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a - b);
}

void multiply() {
    double a, b;
    printf("Enter two numbers for multiplication: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a * b);
}

void divide() {
    double a, b;
    printf("Enter two numbers for division: ");
    scanf("%lf %lf", &a, &b);
    if (b == 0) {
        printf("Error: Division by zero is not allowed.\n");
    } else {
        printf("Result: %.2lf\n", a / b);
    }
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void square_root() {
    double number;
    printf("Enter a number to find its square root: ");
    scanf("%lf", &number);
    if (number < 0) {
        printf("Error: Square root of a negative number is not defined.\n");
    } else {
        printf("Result: %.2lf\n", sqrt(number));
    }
}