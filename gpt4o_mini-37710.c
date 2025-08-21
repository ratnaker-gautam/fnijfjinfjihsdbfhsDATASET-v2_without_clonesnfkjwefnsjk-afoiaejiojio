//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void display_menu() {
    printf("\n========== Scientific Calculator ==========\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power (x^y)\n");
    printf("6. Square Root\n");
    printf("7. Sine (in radians)\n");
    printf("8. Cosine (in radians)\n");
    printf("9. Tangent (in radians)\n");
    printf("10. Exit\n");
    printf("==========================================\n");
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
        printf("Error: Division by zero is undefined!\n");
        return 0;
    }
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double square_root(double number) {
    if (number < 0) {
        printf("Error: Cannot compute the square root of a negative number!\n");
        return 0;
    }
    return sqrt(number);
}

double sine(double angle) {
    return sin(angle);
}

double cosine(double angle) {
    return cos(angle);
}

double tangent(double angle) {
    return tan(angle);
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        display_menu();
        printf("Choose an operation (1-10): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 10.\n");
            while(getchar() != '\n'); // clear input buffer
            continue;
        }

        if (choice == 10) {
            printf("Exiting calculator. Goodbye!\n");
            break;
        }
        
        switch (choice) {
            case 1: // Addition
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // clear input buffer
                    continue;
                }
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 2: // Subtraction
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // clear input buffer
                    continue;
                }
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 3: // Multiplication
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // clear input buffer
                    continue;
                }
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 4: // Division
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // clear input buffer
                    continue;
                }
                result = divide(num1, num2);
                if (num2 != 0) // Only display result if division is valid
                    printf("Result: %.2lf\n", result);
                break;

            case 5: // Power
                printf("Enter base and exponent: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // clear input buffer
                    continue;
                }
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 6: // Square Root
                printf("Enter a number: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    while(getchar() != '\n'); // clear input buffer
                    continue;
                }
                result = square_root(num1);
                if (num1 >= 0) // Only display result if input is valid
                    printf("Result: %.2lf\n", result);
                break;

            case 7: // Sine
                printf("Enter angle in radians: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    while(getchar() != '\n'); // clear input buffer
                    continue;
                }
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 8: // Cosine
                printf("Enter angle in radians: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    while(getchar() != '\n'); // clear input buffer
                    continue;
                }
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 9: // Tangent
                printf("Enter angle in radians: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    while(getchar() != '\n'); // clear input buffer
                    continue;
                }
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;

            default:
                printf("Invalid choice. Please select an operation between 1 and 10.\n");
        }
    }
    return 0;
}