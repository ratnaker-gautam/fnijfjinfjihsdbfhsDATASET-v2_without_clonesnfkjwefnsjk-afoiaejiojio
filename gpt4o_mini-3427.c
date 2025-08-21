//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: introspective
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double squareRoot(double a);
double logarithm(double a);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);

int main() {
    int choice;
    double num1, num2;
    while (1) {
        displayMenu();
        printf("Enter your choice (1-11, or 0 to exit): ");
        scanf("%d", &choice);
        
        // Exit condition
        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }
        
        // Switch-case to handle user choice
        switch (choice) {
            case 1: // Addition
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", add(num1, num2));
                break;
            case 2: // Subtraction
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;
            case 3: // Multiplication
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;
            case 4: // Division
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                if (num2 != 0) {
                    printf("Result: %.2lf\n", divide(num1, num2));
                } else {
                    printf("Error: Division by zero.\n");
                }
                break;
            case 5: // Power
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;
            case 6: // Square Root
                printf("Enter a number: ");
                scanf("%lf", &num1);
                if (num1 >= 0) {
                    printf("Result: %.2lf\n", squareRoot(num1));
                } else {
                    printf("Error: Square root of negative number is not defined.\n");
                }
                break;
            case 7: // Logarithm
                printf("Enter a number: ");
                scanf("%lf", &num1);
                if (num1 > 0) {
                    printf("Result: %.2lf\n", logarithm(num1));
                } else {
                    printf("Error: Logarithm of non-positive number is not defined.\n");
                }
                break;
            case 8: // Sine
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", sine(num1));
                break;
            case 9: // Cosine
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", cosine(num1));
                break;
            case 10: // Tangent
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", tangent(num1));
                break;
            default:
                printf("Invalid choice! Please select between 0 - 11.\n");
                break;
        }
    }
    return 0;
}

void displayMenu() {
    // Display the available operations
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Logarithm\n");
    printf("8. Sine\n");
    printf("9. Cosine\n");
    printf("10. Tangent\n");
    printf("0. Exit\n");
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

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    return sqrt(a);
}

double logarithm(double a) {
    return log(a); // Natural logarithm
}

double sine(double angle) {
    return sin(angle * (M_PI / 180)); // Convert degrees to radians
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180)); // Convert degrees to radians
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180)); // Convert degrees to radians
}