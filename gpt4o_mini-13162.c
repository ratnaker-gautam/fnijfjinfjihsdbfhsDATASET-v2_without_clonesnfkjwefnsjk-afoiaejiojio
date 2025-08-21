//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void add();
void subtract();
void multiply();
void divide();
void power();
void root();
void log_base_10();
void menu();

int main() {
    int choice;
    do {
        menu();
        printf("Select an operation (1-9) or 0 to exit: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: add(); break;
            case 2: subtract(); break;
            case 3: multiply(); break;
            case 4: divide(); break;
            case 5: power(); break;
            case 6: root(); break;
            case 7: log_base_10(); break;
            case 0: printf("Exiting the calculator. Goodbye!\n"); break;
            default: printf("Invalid choice! Please select again.\n");
        }
    } while(choice != 0);

    return 0;
}

void menu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Logarithm (base 10)\n");
    printf("0. Exit\n");
}

void add() {
    double num1, num2;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf\n", num1 + num2);
}

void subtract() {
    double num1, num2;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf\n", num1 - num2);
}

void multiply() {
    double num1, num2;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf\n", num1 * num2);
}

void divide() {
    double num1, num2;
    printf("Enter two numbers to divide: ");
    scanf("%lf %lf", &num1, &num2);
    if (num2 != 0) {
        printf("Result: %.2lf\n", num1 / num2);
    } else {
        printf("Error! Division by zero.\n");
    }
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void root() {
    double num;
    printf("Enter a number to find the square root: ");
    scanf("%lf", &num);
    if (num >= 0) {
        printf("Result: %.2lf\n", sqrt(num));
    } else {
        printf("Error! Cannot find square root of a negative number.\n");
    }
}

void log_base_10() {
    double num;
    printf("Enter a number to find its logarithm (base 10): ");
    scanf("%lf", &num);
    if (num > 0) {
        printf("Result: %.2lf\n", log10(num));
    } else {
        printf("Error! Logarithm undefined for non-positive numbers.\n");
    }
}