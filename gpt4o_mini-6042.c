//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void showMenu();
void add();
void subtract();
void multiply();
void divide();
void sine();
void cosine();
void tangent();
void power();
void squareRoot();
void logBase10();
void exitCalculator();

int main() {
    int choice;

    do {
        showMenu();
        printf("Enter your choice (1-10): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add(); break;
            case 2: subtract(); break;
            case 3: multiply(); break;
            case 4: divide(); break;
            case 5: sine(); break;
            case 6: cosine(); break;
            case 7: tangent(); break;
            case 8: power(); break;
            case 9: squareRoot(); break;
            case 10: logBase10(); break;
            case 11: exitCalculator(); break;
            default: printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 11);

    return 0;
}

void showMenu() {
    printf("\n---- Scientific Calculator ----\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Sine\n");
    printf("6. Cosine\n");
    printf("7. Tangent\n");
    printf("8. Power\n");
    printf("9. Square Root\n");
    printf("10. Log Base 10\n");
    printf("11. Exit\n");
}

void add() {
    double a, b;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a + b);
}

void subtract() {
    double a, b;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a - b);
}

void multiply() {
    double a, b;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a * b);
}

void divide() {
    double a, b;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &a, &b);
    if (b != 0)
        printf("Result: %.2lf\n", a / b);
    else
        printf("Error: Division by zero!\n");
}

void sine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180); // Convert to radians
    printf("Result: %.2lf\n", sin(angle));
}

void cosine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180); // Convert to radians
    printf("Result: %.2lf\n", cos(angle));
}

void tangent() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180); // Convert to radians
    printf("Result: %.2lf\n", tan(angle));
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void squareRoot() {
    double number;
    printf("Enter number: ");
    scanf("%lf", &number);
    if (number < 0)
        printf("Error: Negative input for square root!\n");
    else
        printf("Result: %.2lf\n", sqrt(number));
}

void logBase10() {
    double number;
    printf("Enter number: ");
    scanf("%lf", &number);
    if (number <= 0)
        printf("Error: Logarithm of non-positive number!\n");
    else
        printf("Result: %.2lf\n", log10(number));
}

void exitCalculator() {
    printf("Exiting the calculator. Goodbye!\n");
}