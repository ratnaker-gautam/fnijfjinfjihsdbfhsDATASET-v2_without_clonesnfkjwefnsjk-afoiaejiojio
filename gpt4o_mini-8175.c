//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT_LENGTH 100

// Function prototypes
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double square_root(double a);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);
void print_menu();
void execute_operation(int choice);

typedef struct {
    char *name;
    double (*function)(double, double);
} Operation;

typedef struct {
    char *name;
    double (*function)(double);
} UnaryOperation;

// Operations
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
        printf("Error: Division by zero!\n");
        return 0; // Return zero for this context
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if (a < 0) {
        printf("Error: Square root of a negative number!\n");
        return -1; // Indicate an error
    }
    return sqrt(a);
}

// Unary Operations
double sine(double angle) {
    return sin(angle * (M_PI / 180)); // Convert angle to radians
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180)); // Convert angle to radians
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180)); // Convert angle to radians
}

// Print Menu
void print_menu() {
    printf("Scientific Calculator\n");
    printf("Select operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("0. Exit\n");
}

// Execute Operation
void execute_operation(int choice) {
    double num1, num2, result;

    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = add(num1, num2);
            printf("Result: %lf\n", result);
            break;

        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = subtract(num1, num2);
            printf("Result: %lf\n", result);
            break;

        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = multiply(num1, num2);
            printf("Result: %lf\n", result);
            break;

        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = divide(num1, num2);
            printf("Result: %lf\n", result);
            break;

        case 5:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &num1, &num2);
            result = power(num1, num2);
            printf("Result: %lf\n", result);
            break;

        case 6:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = square_root(num1);
            if (result != -1) {
                printf("Result: %lf\n", result);
            }
            break;

        case 7:
            printf("Enter angle in degrees: ");
            scanf("%lf", &num1);
            result = sine(num1);
            printf("Result: %lf\n", result);
            break;

        case 8:
            printf("Enter angle in degrees: ");
            scanf("%lf", &num1);
            result = cosine(num1);
            printf("Result: %lf\n", result);
            break;

        case 9:
            printf("Enter angle in degrees: ");
            scanf("%lf", &num1);
            result = tangent(num1);
            printf("Result: %lf\n", result);
            break;

        case 0:
            printf("Exiting calculator.\n");
            exit(0);

        default:
            printf("Invalid selection. Please try again.\n");
            break;
    }
}

// Main function
int main() {
    int choice;

    while (1) {
        print_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        execute_operation(choice);
    }

    return 0;
}