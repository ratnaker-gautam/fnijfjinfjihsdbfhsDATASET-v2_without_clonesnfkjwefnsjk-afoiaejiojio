//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: recursive
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("Scientific Calculator\n");
    printf("Select an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Sine\n");
    printf("7. Cosine\n");
    printf("8. Tangent\n");
    printf("9. Exit\n");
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
    if (b != 0)
        return a / b;
    else {
        printf("Error: Division by zero!\n");
        return 0;
    }
}

double exponentiate(double base, double exponent) {
    return pow(base, exponent);
}

double sine(double angle) {
    return sin(angle * (M_PI / 180.0));  // Convert degree to radian
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180.0));  // Convert degree to radian
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180.0));  // Convert degree to radian
}

void calculator() {
    int choice;
    double result, a, b;

    displayMenu();
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = add(a, b);
            printf("Result: %.2lf\n", result);
            calculator();  // Recursive call
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = subtract(a, b);
            printf("Result: %.2lf\n", result);
            calculator();  // Recursive call
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = multiply(a, b);
            printf("Result: %.2lf\n", result);
            calculator();  // Recursive call
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = divide(a, b);
            if (b != 0) printf("Result: %.2lf\n", result);
            calculator();  // Recursive call
            break;
        case 5:
            printf("Enter the base and exponent: ");
            scanf("%lf %lf", &a, &b);
            result = exponentiate(a, b);
            printf("Result: %.2lf\n", result);
            calculator();  // Recursive call
            break;
        case 6:
            printf("Enter the angle in degrees: ");
            scanf("%lf", &a);
            result = sine(a);
            printf("Result: %.2lf\n", result);
            calculator();  // Recursive call
            break;
        case 7:
            printf("Enter the angle in degrees: ");
            scanf("%lf", &a);
            result = cosine(a);
            printf("Result: %.2lf\n", result);
            calculator();  // Recursive call
            break;
        case 8:
            printf("Enter the angle in degrees: ");
            scanf("%lf", &a);
            result = tangent(a);
            printf("Result: %.2lf\n", result);
            calculator();  // Recursive call
            break;
        case 9:
            printf("Exiting the calculator. Goodbye!\n");
            return;  // Base case to end recursion
        default:
            printf("Invalid choice. Please try again.\n");
            calculator();  // Recursive call
            break;
    }
}

int main() {
    calculator();
    return 0;
}