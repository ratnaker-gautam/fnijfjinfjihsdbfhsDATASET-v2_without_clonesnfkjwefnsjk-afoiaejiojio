//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
#include <stdio.h>
#include <math.h>

void printMenu() {
    printf("\n--- Welcome to the Surprise Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Sine\n");
    printf("6. Cosine\n");
    printf("7. Tangent\n");
    printf("8. Logarithm\n");
    printf("9. Exponential\n");
    printf("0. Exit\n");
    printf("Choose an operation (0-9): ");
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
        printf("Error: Division by zero is not allowed!\n");
        return NAN; // Not a Number
    }
    return a / b;
}

double sine(double angle) {
    return sin(angle * M_PI / 180); // Convert degrees to radians
}

double cosine(double angle) {
    return cos(angle * M_PI / 180); // Convert degrees to radians
}

double tangent(double angle) {
    return tan(angle * M_PI / 180); // Convert degrees to radians
}

double logarithm(double value) {
    if (value <= 0) {
        printf("Error: Logarithm of non-positive values is undefined!\n");
        return NAN; // Not a Number
    }
    return log(value);
}

double exponential(double value) {
    return exp(value);
}

int main() {
    int choice;
    double num1, num2;
    
    do {
        printMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf + %.2lf = %.2lf\n", num1, num2, add(num1, num2));
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf - %.2lf = %.2lf\n", num1, num2, subtract(num1, num2));
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf * %.2lf = %.2lf\n", num1, num2, multiply(num1, num2));
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf / %.2lf = %.2lf\n", num1, num2, divide(num1, num2));
                break;

            case 5:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: sin(%.2lf) = %.2lf\n", num1, sine(num1));
                break;

            case 6:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: cos(%.2lf) = %.2lf\n", num1, cosine(num1));
                break;

            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: tan(%.2lf) = %.2lf\n", num1, tangent(num1));
                break;

            case 8:
                printf("Enter a value: ");
                scanf("%lf", &num1);
                printf("Result: log(%.2lf) = %.2lf\n", num1, logarithm(num1));
                break;

            case 9:
                printf("Enter a value: ");
                scanf("%lf", &num1);
                printf("Result: exp(%.2lf) = %.2lf\n", num1, exponential(num1));
                break;

            case 0:
                printf("Exiting the calculator. Thank you for using it! Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please select from 0-9.\n");
        }
    } while (choice != 0);

    return 0;
}