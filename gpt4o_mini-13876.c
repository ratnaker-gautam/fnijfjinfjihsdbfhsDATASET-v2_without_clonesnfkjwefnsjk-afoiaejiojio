//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

// Function prototypes
void printMenu();
void performOperation(int choice);
void add(double a, double b);
void subtract(double a, double b);
void multiply(double a, double b);
void divide(double a, double b);
void power(double base, double exp);
void squareRoot(double a);
void logarithm(double a);
void sine(double angle);
void cosine(double angle);
void tangent(double angle);

int main() {
    int choice;

    // Welcome message
    printf("****************************************\n");
    printf("      Welcome to the Scientific Calculator!\n");
    printf("****************************************\n");

    // Display menu until user chooses to exit
    do {
        printMenu();
        printf("Please select an operation (1-10, 0 to exit): ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 10) {
            performOperation(choice);
        } else if (choice != 0) {
            printf("Invalid choice. Please try again!\n");
        }
    } while (choice != 0);

    printf("Thank you for using the Scientific Calculator! Goodbye!\n");
    return 0;
}

// Function to print the calculator menu
void printMenu() {
    printf("\n");
    printf("Choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Logarithm\n");
    printf("8. Sine (in degrees)\n");
    printf("9. Cosine (in degrees)\n");
    printf("10. Tangent (in degrees)\n");
    printf("0. Exit\n");
}

// Function to perform selected operation
void performOperation(int choice) {
    double num1, num2;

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
            squareRoot(num1);
            break;
        case 7:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            logarithm(num1);
            break;
        case 8:
            printf("Enter angle in degrees: ");
            scanf("%lf", &num1);
            sine(num1);
            break;
        case 9:
            printf("Enter angle in degrees: ");
            scanf("%lf", &num1);
            cosine(num1);
            break;
        case 10:
            printf("Enter angle in degrees: ");
            scanf("%lf", &num1);
            tangent(num1);
            break;
    }
}

// Addition function
void add(double a, double b) {
    printf("Result: %.2lf\n", a + b);
}

// Subtraction function
void subtract(double a, double b) {
    printf("Result: %.2lf\n", a - b);
}

// Multiplication function
void multiply(double a, double b) {
    printf("Result: %.2lf\n", a * b);
}

// Division function
void divide(double a, double b) {
    if (b != 0) {
        printf("Result: %.2lf\n", a / b);
    } else {
        printf("Error: Division by zero!\n");
    }
}

// Power function
void power(double base, double exp) {
    printf("Result: %.2lf\n", pow(base, exp));
}

// Square Root function
void squareRoot(double a) {
    if (a >= 0) {
        printf("Result: %.2lf\n", sqrt(a));
    } else {
        printf("Error: Negative input for square root!\n");
    }
}

// Logarithm function
void logarithm(double a) {
    if (a > 0) {
        printf("Result: %.2lf\n", log(a));
    } else {
        printf("Error: Logarithm of non-positive number!\n");
    }
}

// Sine function
void sine(double angle) {
    printf("Result: %.2lf\n", sin(angle * M_PI / 180));
}

// Cosine function
void cosine(double angle) {
    printf("Result: %.2lf\n", cos(angle * M_PI / 180));
}

// Tangent function
void tangent(double angle) {
    printf("Result: %.2lf\n", tan(angle * M_PI / 180));
}