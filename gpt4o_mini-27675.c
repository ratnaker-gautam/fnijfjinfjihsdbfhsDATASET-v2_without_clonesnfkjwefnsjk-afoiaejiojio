//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void add(double a, double b) {
    printf("Result: %.2lf\n", a + b);
}

void subtract(double a, double b) {
    printf("Result: %.2lf\n", a - b);
}

void multiply(double a, double b) {
    printf("Result: %.2lf\n", a * b);
}

void divide(double a, double b) {
    if (b == 0) {
        printf("Error: Division by zero is not allowed.\n");
    } else {
        printf("Result: %.2lf\n", a / b);
    }
}

void power(double base, double exponent) {
    printf("Result: %.2lf\n", pow(base, exponent));
}

void square_root(double a) {
    if (a < 0) {
        printf("Error: Square root of negative number.\n");
    } else {
        printf("Result: %.2lf\n", sqrt(a));
    }
}

void show_menu() {
    printf("\nScientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("0. Exit\n");
    printf("Select an option: ");
}

int main() {
    int choice;
    double num1, num2;
    
    while (1) {
        show_menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                add(num1, num2);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                subtract(num1, num2);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                multiply(num1, num2);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                divide(num1, num2);
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                power(num1, num2);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                square_root(num1);
                break;
            case 0:
                printf("Exiting the calculator...\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    
    return 0;
}