//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void showMenu();
void performOperation(int choice);
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double logarithm(double value);
double sine(double angle, int mode);
double cosine(double angle, int mode);
double tangent(double angle, int mode);
void calculateAgain();

// Constants for mode
#define RADIANS 1
#define DEGREES 2

int main() {
    showMenu();
    return 0;
}

// Function to display operation menu
void showMenu() {
    int choice;
    while (1) {
        printf("\n===== Scientific Calculator =====\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Power\n");
        printf("6. Logarithm\n");
        printf("7. Sine\n");
        printf("8. Cosine\n");
        printf("9. Tangent\n");
        printf("0. Exit\n");
        printf("Please choose an operation (0-9): ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the calculator...\n");
            exit(0);
        }

        if (choice < 0 || choice > 9) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        performOperation(choice);
    }
}

// Function to perform the selected operation
void performOperation(int choice) {
    double a, b;
    int mode;

    switch (choice) {
        case 1: 
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            printf("Result: %.2lf\n", add(a, b));
            break;
        case 2: 
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            printf("Result: %.2lf\n", subtract(a, b));
            break;
        case 3: 
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            printf("Result: %.2lf\n", multiply(a, b));
            break;
        case 4: 
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            if (b == 0) {
                printf("Division by zero error!\n");
            } else {
                printf("Result: %.2lf\n", divide(a, b));
            }
            break;
        case 5: 
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &a, &b);
            printf("Result: %.2lf\n", power(a, b));
            break;
        case 6: 
            printf("Enter a number: ");
            scanf("%lf", &a);
            if (a <= 0) {
                printf("Logarithm of non-positive number undefined!\n");
            } else {
                printf("Result: %.2lf\n", logarithm(a));
            }
            break;
        case 7: 
        case 8: 
        case 9: 
            printf("Enter angle: ");
            scanf("%lf", &a);
            printf("Choose mode (1 for Radians, 2 for Degrees): ");
            scanf("%d", &mode);
            if (mode == RADIANS) {
                a = a;  // no conversion needed
            } else if (mode == DEGREES) {
                a = (M_PI / 180) * a;  // convert degrees to radians
            } else {
                printf("Invalid mode! Returning.\n");
                return;
            }

            if (choice == 7) {
                printf("Result: %.2lf\n", sine(a, mode));
            } else if (choice == 8) {
                printf("Result: %.2lf\n", cosine(a, mode));
            } else {
                printf("Result: %.2lf\n", tangent(a, mode));
            }
            break;
        default:
            printf("Invalid choice! Please try again.\n");
            break;
    }
    calculateAgain();
}

// Function for addition
double add(double a, double b) {
    return a + b;
}

// Function for subtraction
double subtract(double a, double b) {
    return a - b;
}

// Function for multiplication
double multiply(double a, double b) {
    return a * b;
}

// Function for division
double divide(double a, double b) {
    return a / b;
}

// Function for power
double power(double base, double exponent) {
    return pow(base, exponent);
}

// Function for logarithm
double logarithm(double value) {
    return log(value);
}

// Function for sine
double sine(double angle, int mode) {
    return sin(angle);
}

// Function for cosine
double cosine(double angle, int mode) {
    return cos(angle);
}

// Function for tangent
double tangent(double angle, int mode) {
    return tan(angle);
}

// Function to ask user for another calculation
void calculateAgain() {
    char choice;
    printf("Do you want to perform another calculation? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        showMenu();
    } else {
        printf("Thank you for using the calculator!\n");
        exit(0);
    }
}