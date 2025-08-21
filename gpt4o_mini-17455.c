//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n===========================\n");
    printf("   C Scientific Calculator  \n");
    printf("===========================\n");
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
        printf("Error: Division by zero!\n");
        return 0;
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root!\n");
        return -1;
    }
    return sqrt(a);
}

double sine(double angle) {
    return sin(angle * (M_PI / 180)); // convert angle to radians
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180)); // convert angle to radians
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180)); // convert angle to radians
}

int main() {
    int choice;
    double num1, num2, result;

    do {
        displayMenu();
        printf("Choose an operation (1-10): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 10.\n");
            while(getchar() != '\n'); // clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // clear input buffer
                    break;
                }
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // clear input buffer
                    break;
                }
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // clear input buffer
                    break;
                }
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter two numbers.\n");
                    while(getchar() != '\n'); // clear input buffer
                    break;
                }
                result = divide(num1, num2);
                if (num2 != 0) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 5:
                printf("Enter base and exponent: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter base and exponent.\n");
                    while(getchar() != '\n'); // clear input buffer
                    break;
                }
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter a number: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input. Please enter a number.\n");
                    while(getchar() != '\n'); // clear input buffer
                    break;
                }
                result = squareRoot(num1);
                if (result >= 0) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 7:
                printf("Enter angle in degrees: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input. Please enter an angle.\n");
                    while(getchar() != '\n'); // clear input buffer
                    break;
                }
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                printf("Enter angle in degrees: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input. Please enter an angle.\n");
                    while(getchar() != '\n'); // clear input buffer
                    break;
                }
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                printf("Enter angle in degrees: ");
                if (scanf("%lf", &num1) != 1) {
                    printf("Invalid input. Please enter an angle.\n");
                    while(getchar() != '\n'); // clear input buffer
                    break;
                }
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                printf("Exiting... Thank you for using the calculator!\n");
                break;
            default:
                printf("Invalid choice! Please select a number between 1 and 10.\n");
        }
    } while (choice != 10);

    return 0;
}