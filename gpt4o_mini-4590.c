//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BUFFER_SIZE 100

// Function prototypes
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double squareRoot(double a);
double logarithm(double a);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);
void clearInputBuffer();

int main() {
    char choice[BUFFER_SIZE];
    double num1, num2;
    int operationConfirmed;

    // Main interactive loop
    while (1) {
        displayMenu();
        printf("Select operation (1-10) or [0] to exit: ");
        fgets(choice, BUFFER_SIZE, stdin);
        int operation = atoi(choice);

        if (operation == 0) {
            printf("Exiting the calculator... Goodbye!\n");
            break;
        }

        switch (operation) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", add(num1, num2));
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                if (num2 != 0) {
                    printf("Result: %.2lf\n", divide(num1, num2));
                } else {
                    printf("Error: Division by zero!\n");
                }
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", squareRoot(num1));
                break;
            case 7:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", logarithm(num1));
                break;
            case 8:
                printf("Enter angle in degrees (not radians): ");
                scanf("%lf", &num1);
                printf("Sine: %.2lf, Cosine: %.2lf, Tangent: %.2lf\n", sine(num1), cosine(num1), tangent(num1));
                break;
            default:
                printf("Invalid operation selected!\n");
                break;
        }

        clearInputBuffer();
    }

    return 0;
}

// Function implementations
void displayMenu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Logarithm (base 10)\n");
    printf("8. Trigonometric Functions (sin, cos, tan)\n");
    printf("-----------------------------\n");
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
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root!\n");
        return NAN; // Not a Number
    }
    return sqrt(a);
}

double logarithm(double a) {
    if (a <= 0) {
        printf("Error: Non-positive input for logarithm!\n");
        return NAN; // Not a Number
    }
    return log10(a);
}

double sine(double angle) {
    return sin(angle * M_PI / 180); // Convert to radians
}

double cosine(double angle) {
    return cos(angle * M_PI / 180); // Convert to radians
}

double tangent(double angle) {
    return tan(angle * M_PI / 180); // Convert to radians
}

void clearInputBuffer() {
    while (getchar() != '\n'); // Clear input buffer
}