//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: romantic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

void displayMenu() {
    printf("****************************\n");
    printf("Welcome to Love's Scientific Calculator\n");
    printf("****************************\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Exponentiation (^)\n");
    printf("6. Square Root\n");
    printf("7. Exit\n");
    printf("****************************\n");
}

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    if (b == 0) {
        printf("Oh dear! Division by zero – a lesson in love's boundaries.\n");
        return 0;
    }
    return a / b;
}

double exponentiate(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Alas! The sweet notion of square roots ventures into the realm of imaginary numbers.\n");
        return 0;
    }
    return sqrt(a);
}

void romanticCalculator() {
    int choice;
    double num1, num2;

    while (1) {
        displayMenu();
        printf("Choose your romantic operation: ");
        scanf("%d", &choice);

        if (choice == 7) {
            printf("Parting is such sweet sorrow. Until we meet again...\n");
            break;
        }

        if (choice < 1 || choice > 7) {
            printf("Choose wisely, for in matters of the heart and mathematics, precision is key.\n");
            continue;
        }

        if (choice != 6) {
            printf("Enter first number: ");
            scanf("%lf", &num1);
            printf("Enter second number: ");
            scanf("%lf", &num2);
        } else {
            printf("Enter the number for square root: ");
            scanf("%lf", &num1);
        }

        switch (choice) {
            case 1:
                printf("Your love adds up to: %.2lf\n", add(num1, num2));
                break;
            case 2:
                printf("Subtraction of hearts yields: %.2lf\n", subtract(num1, num2));
                break;
            case 3:
                printf("The product of our souls is: %.2lf\n", multiply(num1, num2));
                break;
            case 4:
                printf("Dividing our dreams results in: %.2lf\n", divide(num1, num2));
                break;
            case 5:
                printf("The power of love raised to %g is: %.2lf\n", num2, exponentiate(num1, num2));
                break;
            case 6:
                printf("The square root of your heart's desire is: %.2lf\n", squareRoot(num1));
                break;
        }
        
        printf("Would you like to calculate again? (y/n): ");
        char repeat;
        scanf(" %c", &repeat);
        if (repeat == 'n' || repeat == 'N') {
            printf("In this grand tapestry of emotions, let us cherish the equations and part.\n");
            break;
        }
    }
}

int main() {
    romanticCalculator();
    return 0;
}