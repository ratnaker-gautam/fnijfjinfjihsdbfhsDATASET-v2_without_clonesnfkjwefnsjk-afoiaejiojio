//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void add();
void subtract();
void multiply();
void divide();
void power();
void squareRoot();
void calculate();

void displayMenu() {
    printf("Welcome to the Scientific Calculator!\n");
    printf("=========================================\n");
    printf("Select an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Exit\n");
    printf("=========================================\n");
}

void add() {
    double a, b;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a + b);
}

void subtract() {
    double a, b;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a - b);
}

void multiply() {
    double a, b;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a * b);
}

void divide() {
    double a, b;
    printf("Enter two numbers to divide: ");
    scanf("%lf %lf", &a, &b);
    if(b != 0) {
        printf("Result: %.2lf\n", a / b);
    } else {
        printf("Error: Division by zero!\n");
    }
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void squareRoot() {
    double a;
    printf("Enter a number to find the square root: ");
    scanf("%lf", &a);
    if(a >= 0) {
        printf("Result: %.2lf\n", sqrt(a));
    } else {
        printf("Error: Cannot compute square root of a negative number!\n");
    }
}

void calculate() {
    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: add(); break;
            case 2: subtract(); break;
            case 3: multiply(); break;
            case 4: divide(); break;
            case 5: power(); break;
            case 6: squareRoot(); break;
            case 7: printf("Thanks for using the calculator! Goodbye!\n"); break;
            default: printf("Invalid choice! Please select again.\n");
        }
    } while(choice != 7);
}

int main() {
    calculate();
    return 0;
}