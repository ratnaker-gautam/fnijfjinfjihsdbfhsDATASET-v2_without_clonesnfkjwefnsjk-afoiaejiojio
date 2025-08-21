//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

void showMenu() {
    printf("Welcome to the Scientific Calculator!\n");
    printf("Please choose an option:\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm (base e)\n");
    printf("11. Exponential (e^x)\n");
    printf("12. Exit\n");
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
        return 0; // Consider this a placeholder
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root!\n");
        return -1; // Placeholder for error
    }
    return sqrt(a);
}

double sine(double a) {
    return sin(a);
}

double cosine(double a) {
    return cos(a);
}

double tangent(double a) {
    return tan(a);
}

double logarithm(double a) {
    if (a <= 0) {
        printf("Error: Logarithm undefined for non-positive values.\n");
        return -1; // Error placeholder
    }
    return log(a);
}

double exponential(double a) {
    return exp(a);
}

int main() {
    int choice;
    double num1, num2;
    
    while (1) {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 12) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        if (choice >= 1 && choice <= 11) {
            printf("Enter the first number: ");
            scanf("%lf", &num1);
            
            if (choice != 6 && choice != 7 && choice != 8 && choice != 9 && choice != 10 && choice != 11) {
                printf("Enter the second number: ");
                scanf("%lf", &num2);
            }
        }

        switch (choice) {
            case 1:
                printf("Result: %.2lf\n", add(num1, num2));
                break;
            case 2:
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;
            case 3:
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;
            case 4:
                printf("Result: %.2lf\n", divide(num1, num2));
                break;
            case 5:
                printf("Result: %.2lf\n", power(num1, num2));
                break;
            case 6:
                printf("Result: %.2lf\n", squareRoot(num1));
                break;
            case 7:
                printf("Result: %.2lf\n", sine(num1));
                break;
            case 8:
                printf("Result: %.2lf\n", cosine(num1));
                break;
            case 9:
                printf("Result: %.2lf\n", tangent(num1));
                break;
            case 10:
                printf("Result: %.2lf\n", logarithm(num1));
                break;
            case 11:
                printf("Result: %.2lf\n", exponential(num1));
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}