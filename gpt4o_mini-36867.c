//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: modular
#include <stdio.h>
#include <math.h>

// Function prototypes
void display_menu();
double add(double, double);
double subtract(double, double);
double multiply(double, double);
double divide(double, double);
double power(double, double);
double square_root(double);
void perform_calculation(int);

int main() {
    int choice;

    do {
        display_menu();
        printf("Enter your choice (1-6), or 0 to exit: ");
        scanf("%d", &choice);
        
        // Perform calculation based on user choice
        if (choice != 0) {
            perform_calculation(choice);
        }
    } while (choice != 0);

    printf("Thank you for using the scientific calculator!\n");
    return 0;
}

// Function to display the calculator menu
void display_menu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
}

// Function to perform addition
double add(double a, double b) {
    return a + b;
}

// Function to perform subtraction
double subtract(double a, double b) {
    return a - b;
}

// Function to perform multiplication
double multiply(double a, double b) {
    return a * b;
}

// Function to perform division
double divide(double a, double b) {
    if (b != 0) {
        return a / b;
    } else {
        printf("Error: Division by zero!\n");
        return 0; // Return 0 to indicate error
    }
}

// Function to perform exponentiation
double power(double base, double exponent) {
    return pow(base, exponent);
}

// Function to calculate square root
double square_root(double x) {
    if (x < 0) {
        printf("Error: Square root of negative number!\n");
        return 0; // Return 0 to indicate error
    }
    return sqrt(x);
}

// Function to perform calculation based on user choice
void perform_calculation(int choice) {
    double num1, num2, result;

    switch (choice) {
        case 1:
            printf("Enter two numbers for addition: ");
            scanf("%lf %lf", &num1, &num2);
            result = add(num1, num2);
            printf("Result: %.2lf\n", result);
            break;

        case 2:
            printf("Enter two numbers for subtraction: ");
            scanf("%lf %lf", &num1, &num2);
            result = subtract(num1, num2);
            printf("Result: %.2lf\n", result);
            break;

        case 3:
            printf("Enter two numbers for multiplication: ");
            scanf("%lf %lf", &num1, &num2);
            result = multiply(num1, num2);
            printf("Result: %.2lf\n", result);
            break;

        case 4:
            printf("Enter two numbers for division: ");
            scanf("%lf %lf", &num1, &num2);
            result = divide(num1, num2);
            printf("Result: %.2lf\n", result);
            break;

        case 5:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &num1, &num2);
            result = power(num1, num2);
            printf("Result: %.2lf\n", result);
            break;

        case 6:
            printf("Enter number for square root: ");
            scanf("%lf", &num1);
            result = square_root(num1);
            printf("Result: %.2lf\n", result);
            break;

        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }
}