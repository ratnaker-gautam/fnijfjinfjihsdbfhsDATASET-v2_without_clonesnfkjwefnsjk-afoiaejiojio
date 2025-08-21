//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function Prototypes
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double squareRoot(double a);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);
void performCalculation(int choice);

int main() {
    int choice;

    do {
        displayMenu();
        printf("What calculation shall we pursue today? (Enter 0 to exit): ");
        scanf("%d", &choice);

        if (choice != 0) {
            performCalculation(choice);
        }

    } while (choice != 0);

    printf("Thank you for using the Curious C Scientific Calculator. Until next time!\n");
    return 0;
}

// Function to display the Menu
void displayMenu() {
    printf("\n------------------------------\n");
    printf(" CURIOUS C SCIENTIFIC CALCULATOR\n");
    printf("------------------------------\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power (x^y)\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("0. Exit\n");
    printf("------------------------------\n");
}

// Addition Function
double add(double a, double b) {
    return a + b;
}

// Subtraction Function
double subtract(double a, double b) {
    return a - b;
}

// Multiplication Function
double multiply(double a, double b) {
    return a * b;
}

// Division Function
double divide(double a, double b) {
    if (b != 0) {
        return a / b;
    } else {
        printf("Error: Division by zero is undefined!\n");
        return 0;
    }
}

// Power Function
double power(double base, double exp) {
    return pow(base, exp);
}

// Square Root Function
double squareRoot(double a) {
    if (a >= 0) {
        return sqrt(a);
    } else {
        printf("Error: Cannot take the square root of a negative number!\n");
        return 0;
    }
}

// Sine Function
double sine(double angle) {
    // Converting angle to radians
    return sin(angle * (M_PI / 180.0));
}

// Cosine Function
double cosine(double angle) {
    // Converting angle to radians
    return cos(angle * (M_PI / 180.0));
}

// Tangent Function
double tangent(double angle) {
    // Converting angle to radians
    return tan(angle * (M_PI / 180.0));
}

// Function to perform the selected calculation
void performCalculation(int choice) {
    double num1, num2, result;

    switch (choice) {
        case 1:
            printf("Enter two numbers to add: ");
            scanf("%lf %lf", &num1, &num2);
            result = add(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case 2:
            printf("Enter two numbers to subtract: ");
            scanf("%lf %lf", &num1, &num2);
            result = subtract(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case 3:
            printf("Enter two numbers to multiply: ");
            scanf("%lf %lf", &num1, &num2);
            result = multiply(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case 4:
            printf("Enter two numbers to divide: ");
            scanf("%lf %lf", &num1, &num2);
            result = divide(num1, num2);
            if (num2 != 0) {
                printf("Result: %.2lf\n", result);
            }
            break;
        case 5:
            printf("Enter base and exponent (base^exp): ");
            scanf("%lf %lf", &num1, &num2);
            result = power(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case 6:
            printf("Enter a number to find the square root: ");
            scanf("%lf", &num1);
            result = squareRoot(num1);
            if (num1 >= 0) {
                printf("Result: %.2lf\n", result);
            }
            break;
        case 7:
            printf("Enter the angle in degrees for sine: ");
            scanf("%lf", &num1);
            result = sine(num1);
            printf("sin(%.2lf) = %.2lf\n", num1, result);
            break;
        case 8:
            printf("Enter the angle in degrees for cosine: ");
            scanf("%lf", &num1);
            result = cosine(num1);
            printf("cos(%.2lf) = %.2lf\n", num1, result);
            break;
        case 9:
            printf("Enter the angle in degrees for tangent: ");
            scanf("%lf", &num1);
            result = tangent(num1);
            printf("tan(%.2lf) = %.2lf\n", num1, result);
            break;
        default:
            printf("Invalid choice! Please try again.\n");
            break;
    }
}