//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define BUFFER_SIZE 256

void printMenu() {
    printf("===== Scientific Calculator =====\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm\n");
    printf("11. Exit\n");
    printf("Select an operation: ");
}

double safeGetDouble() {
    char buffer[BUFFER_SIZE];
    double num;

    while (1) {
        // Clear the buffer and safety check
        memset(buffer, 0, sizeof(buffer));
        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) {
            printf("Input error. Please try again.\n");
            continue;
        }

        // Validate input
        if (sscanf(buffer, "%lf", &num) != 1) {
            printf("Invalid input, please enter a number: ");
            continue;
        }

        return num;
    }
}

void add() {
    printf("Enter first number: ");
    double a = safeGetDouble();
    printf("Enter second number: ");
    double b = safeGetDouble();
    printf("Result: %.2lf\n", a + b);
}

void subtract() {
    printf("Enter first number: ");
    double a = safeGetDouble();
    printf("Enter second number: ");
    double b = safeGetDouble();
    printf("Result: %.2lf\n", a - b);
}

void multiply() {
    printf("Enter first number: ");
    double a = safeGetDouble();
    printf("Enter second number: ");
    double b = safeGetDouble();
    printf("Result: %.2lf\n", a * b);
}

void divide() {
    printf("Enter numerator: ");
    double a = safeGetDouble();
    double b;
    while (1) {
        printf("Enter denominator (non-zero): ");
        b = safeGetDouble();
        if (b == 0) {
            printf("Denominator cannot be zero. Please enter a valid number.\n");
        } else {
            break;
        }
    }
    printf("Result: %.2lf\n", a / b);
}

void squareRoot() {
    printf("Enter number for square root: ");
    double a = safeGetDouble();
    if (a < 0) {
        printf("Cannot compute the square root of a negative number!\n");
    } else {
        printf("Result: %.2lf\n", sqrt(a));
    }
}

void power() {
    printf("Enter base: ");
    double a = safeGetDouble();
    printf("Enter exponent: ");
    double b = safeGetDouble();
    printf("Result: %.2lf\n", pow(a, b));
}

void sine() {
    printf("Enter angle in degrees: ");
    double angle = safeGetDouble();
    printf("Result: %.2lf\n", sin(angle * (M_PI / 180.0)));
}

void cosine() {
    printf("Enter angle in degrees: ");
    double angle = safeGetDouble();
    printf("Result: %.2lf\n", cos(angle * (M_PI / 180.0)));
}

void tangent() {
    printf("Enter angle in degrees: ");
    double angle = safeGetDouble();
    printf("Result: %.2lf\n", tan(angle * (M_PI / 180.0)));
}

void logarithm() {
    printf("Enter number for logarithm: ");
    double a = safeGetDouble();
    if (a <= 0) {
        printf("Logarithm is defined only for positive numbers!\n");
    } else {
        printf("Result: %.2lf\n", log(a));
    }
}

int main() {
    int choice;

    while (1) {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice. Please enter a number between 1 and 11.\n");
            while (getchar() != '\n'); // clear the input buffer
            continue;
        }

        if (choice < 1 || choice > 11) {
            printf("Invalid choice. Please select a valid option.\n");
            continue;
        }

        if (choice == 11) {
            printf("Exiting the calculator. Stay safe!\n");
            break;
        }

        switch (choice) {
            case 1: add(); break;
            case 2: subtract(); break;
            case 3: multiply(); break;
            case 4: divide(); break;
            case 5: squareRoot(); break;
            case 6: power(); break;
            case 7: sine(); break;
            case 8: cosine(); break;
            case 9: tangent(); break;
            case 10: logarithm(); break;
            default: printf("Unexpected error occurred! Double-check your inputs!\n");
        }
    }

    return 0;
}