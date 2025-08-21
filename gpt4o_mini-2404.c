//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

void add();
void subtract();
void multiply();
void divide();
void squareRoot();
void power();
void showMenu();
void clearInputBuffer();

int main() {
    int choice;
    do {
        showMenu();
        printf("Select an operation (1-7) or 0 to exit: ");
        scanf("%d", &choice);
        clearInputBuffer();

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
                squareRoot(); 
                break;
            case 6: 
                power(); 
                break;
            case 0: 
                printf("Exiting the calculator. Goodbye!\n"); 
                break;
            default: 
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 0);
    
    return 0;
}

void showMenu() {
    printf("\n------- C Scientific Calculator -------\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("0. Exit\n");
    printf("---------------------------------------\n");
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
    if (b != 0) {
        printf("Result: %.2lf\n", a / b);
    } else {
        printf("Error! Division by zero.\n");
    }
}

void squareRoot() {
    double a;
    printf("Enter a number to find its square root: ");
    scanf("%lf", &a);
    if (a < 0) {
        printf("Error! Cannot compute the square root of a negative number.\n");
    } else {
        printf("Square Root: %.2lf\n", sqrt(a));
    }
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void clearInputBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}