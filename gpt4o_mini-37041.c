//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void printMenu() {
    printf("\nScientific Calculator Menu:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Exit\n");
    printf("Choose an operation (1-10): ");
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
        printf("Error: Division by zero.\n");
        return 0;
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Negative number for square root.\n");
        return -1;
    }
    return sqrt(a);
}

double sine(double angle) {
    return sin(angle * (M_PI / 180)); // Convert to radians
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180)); // Convert to radians
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180)); // Convert to radians
}

int main() {
    int choice;
    double a, b;
    
    do {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1-10.\n");
            while(getchar() != '\n'); // Clear invalid input
            continue; // Restart the loop
        }

        switch(choice) {
            case 1:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &a, &b) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // Clear invalid input
                    break; // Break the switch
                }
                printf("Result: %.2lf\n", add(a, b));
                break;

            case 2:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &a, &b) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // Clear invalid input
                    break; // Break the switch
                }
                printf("Result: %.2lf\n", subtract(a, b));
                break;

            case 3:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &a, &b) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // Clear invalid input
                    break; // Break the switch
                }
                printf("Result: %.2lf\n", multiply(a, b));
                break;

            case 4:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &a, &b) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // Clear invalid input
                    break; // Break the switch
                }
                printf("Result: %.2lf\n", divide(a, b));
                break;

            case 5:
                printf("Enter base and exponent: ");
                if (scanf("%lf %lf", &a, &b) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // Clear invalid input
                    break; // Break the switch
                }
                printf("Result: %.2lf\n", power(a, b));
                break;

            case 6:
                printf("Enter number: ");
                if (scanf("%lf", &a) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    while(getchar() != '\n'); // Clear invalid input
                    break; // Break the switch
                }
                printf("Result: %.2lf\n", squareRoot(a));
                break;

            case 7:
                printf("Enter angle in degrees: ");
                if (scanf("%lf", &a) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    while(getchar() != '\n'); // Clear invalid input
                    break; // Break the switch
                }
                printf("Result: %.2lf\n", sine(a));
                break;

            case 8:
                printf("Enter angle in degrees: ");
                if (scanf("%lf", &a) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    while(getchar() != '\n'); // Clear invalid input
                    break; // Break the switch
                }
                printf("Result: %.2lf\n", cosine(a));
                break;

            case 9:
                printf("Enter angle in degrees: ");
                if (scanf("%lf", &a) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    while(getchar() != '\n'); // Clear invalid input
                    break; // Break the switch
                }
                printf("Result: %.2lf\n", tangent(a));
                break;

            case 10:
                printf("Exiting the calculator. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please enter a number between 1-10.\n");
        }
    } while (choice != 10);

    return 0;
}