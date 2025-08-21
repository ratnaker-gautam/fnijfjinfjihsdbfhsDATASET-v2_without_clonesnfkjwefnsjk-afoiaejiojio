//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: creative
#include <stdio.h>
#include <math.h>

#define MAX_NUM 20

void displayMenu() {
    printf("\n--- Welcome to the Magical Arithmetic Machine ---\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Exit\n");
    printf("Please choose an operation (1-7): ");
}

int getNumber(char *prompt) {
    int num;
    printf("%s", prompt);
    scanf("%d", &num);
    return num;
}

void addition() {
    int a, b;
    a = getNumber("Enter the first number: ");
    b = getNumber("Enter the second number: ");
    printf("Result of %d + %d = %d\n", a, b, a + b);
}

void subtraction() {
    int a, b;
    a = getNumber("Enter the first number: ");
    b = getNumber("Enter the second number: ");
    printf("Result of %d - %d = %d\n", a, b, a - b);
}

void multiplication() {
    int a, b;
    a = getNumber("Enter the first number: ");
    b = getNumber("Enter the second number: ");
    printf("Result of %d * %d = %d\n", a, b, a * b);
}

void division() {
    int a, b;
    a = getNumber("Enter the numerator: ");
    b = getNumber("Enter the denominator: ");
    if (b != 0) {
        printf("Result of %d / %d = %.2f\n", a, b, (float)a / b);
    } else {
        printf("Error: Division by zero is undefined!\n");
    }
}

void power() {
    int base, exponent;
    base = getNumber("Enter the base: ");
    exponent = getNumber("Enter the exponent: ");
    printf("Result of %d ^ %d = %.2f\n", base, exponent, pow(base, exponent));
}

void squareRoot() {
    int a;
    a = getNumber("Enter a non-negative number: ");
    if (a < 0) {
        printf("Error: Cannot take the square root of a negative number!\n");
    } else {
        printf("Result of sqrt(%d) = %.2f\n", a, sqrt(a));
    }
}

int main() {
    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                addition();
                break;
            case 2:
                subtraction();
                break;
            case 3:
                multiplication();
                break;
            case 4:
                division();
                break;
            case 5:
                power();
                break;
            case 6:
                squareRoot();
                break;
            case 7:
                printf("Thank you for using the Magical Arithmetic Machine! Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please select a number between 1 and 7.\n");
        }
    } while (choice != 7);
    
    return 0;
}