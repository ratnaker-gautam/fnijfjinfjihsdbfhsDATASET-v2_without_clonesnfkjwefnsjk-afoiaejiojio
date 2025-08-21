//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function Declarations
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double square(double a);
double squareRoot(double a);
double power(double base, double exponent);
void clearInputBuffer();

int main() {
    int choice;
    double num1, num2, result;
    
    while (1) {
        displayMenu();

        printf("Enter your choice (1-8), or 0 to exit: ");
        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        if (choice >= 1 && choice <= 8) {
            if (choice == 6) { // Square or Square Root
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = (choice == 6) ? square(num1) : squareRoot(num1);
                printf("Result: %.2lf\n", result);
            } else {
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                switch (choice) {
                    case 1: result = add(num1, num2); break;
                    case 2: result = subtract(num1, num2); break;
                    case 3: result = multiply(num1, num2); break;
                    case 4: 
                        if (num2 == 0) {
                            printf("Error: Division by zero is not allowed.\n");
                            continue;
                        }
                        result = divide(num1, num2); 
                        break;
                    case 5: result = power(num1, num2); break;
                    default: printf("Invalid choice.\n"); continue;
                }
                printf("Result: %.2lf\n", result);
            }
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Add (+)\n");
    printf("2. Subtract (-)\n");
    printf("3. Multiply (*)\n");
    printf("4. Divide (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square (x^2)\n");
    printf("7. Square Root (√x)\n");
    printf("8. Trigonometric Sin (sin)\n");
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

double square(double a) {
    return a * a;
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root.\n");
        return -1;
    }
    return sqrt(a);
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}