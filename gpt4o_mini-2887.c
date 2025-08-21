//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("*****************************************\n");
    printf("           Welcome to Math Fun!         \n");
    printf("*****************************************\n");
    printf("Choose a mathematical operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Exit\n");
    printf("Please enter your choice (1-7): ");
}

void addition() {
    double a, b;
    printf("You chose Addition! 😊\n");
    printf("Enter two numbers to add:\n");
    printf("First number: ");
    scanf("%lf", &a);
    printf("Second number: ");
    scanf("%lf", &b);
    printf("Result: %.2f + %.2f = %.2f\n\n", a, b, a + b);
}

void subtraction() {
    double a, b;
    printf("You chose Subtraction! ✌️\n");
    printf("Enter two numbers:\n");
    printf("Minuend: ");
    scanf("%lf", &a);
    printf("Subtrahend: ");
    scanf("%lf", &b);
    printf("Result: %.2f - %.2f = %.2f\n\n", a, b, a - b);
}

void multiplication() {
    double a, b;
    printf("You chose Multiplication! ✨\n");
    printf("Enter two numbers to multiply:\n");
    printf("First number: ");
    scanf("%lf", &a);
    printf("Second number: ");
    scanf("%lf", &b);
    printf("Result: %.2f * %.2f = %.2f\n\n", a, b, a * b);
}

void division() {
    double a, b;
    printf("You chose Division! 🎉\n");
    printf("Enter two numbers:\n");
    printf("Dividend: ");
    scanf("%lf", &a);
    printf("Divisor: ");
    scanf("%lf", &b);
    if (b != 0) {
        printf("Result: %.2f / %.2f = %.2f\n\n", a, b, a / b);
    } else {
        printf("Error: Division by zero is not allowed! 🙈\n\n");
    }
}

void squareRoot() {
    double a;
    printf("You chose Square Root! 🌼\n");
    printf("Enter a number to find its square root:\n");
    printf("Number: ");
    scanf("%lf", &a);
    if (a >= 0) {
        printf("Result: √%.2f = %.2f\n\n", a, sqrt(a));
    } else {
        printf("Error: Cannot compute square root of a negative number! 🙁\n\n");
    }
}

void power() {
    double base, exponent;
    printf("You chose Power! 🚀\n");
    printf("Enter base and exponent:\n");
    printf("Base: ");
    scanf("%lf", &base);
    printf("Exponent: ");
    scanf("%lf", &exponent);
    printf("Result: %.2f ^ %.2f = %.2f\n\n", base, exponent, pow(base, exponent));
}

int main() {
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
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
                squareRoot();
                break;
            case 6:
                power();
                break;
            case 7:
                printf("Thank you for playing with Math Fun! 🌟\n");
                printf("Have a great day! 👋\n");
                exit(0);
            default:
                printf("Invalid choice! Please choose a number between 1 and 7. 😅\n\n");
        }
    }

    return 0;
}