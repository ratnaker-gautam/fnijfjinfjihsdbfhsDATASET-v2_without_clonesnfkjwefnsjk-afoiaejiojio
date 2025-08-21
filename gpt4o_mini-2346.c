//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: authentic
#include <stdio.h>
#include <math.h>

void add();
void subtract();
void multiply();
void divide();
void power();
void squareRoot();
void logBase10();
void sine();
void cosine();
void tangent();
void showMenu();

int main() {
    int choice;

    while (1) {
        showMenu();
        printf("Enter your choice (or 0 to exit): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add(); break;
            case 2: subtract(); break;
            case 3: multiply(); break;
            case 4: divide(); break;
            case 5: power(); break;
            case 6: squareRoot(); break;
            case 7: logBase10(); break;
            case 8: sine(); break;
            case 9: cosine(); break;
            case 10: tangent(); break;
            case 0: printf("Exiting the calculator. Goodbye!\n"); return 0;
            default: printf("Invalid choice. Please try again.\n"); break;
        }
    }

    return 0;
}

void showMenu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power (x^y)\n");
    printf("6. Square Root\n");
    printf("7. Log Base 10\n");
    printf("8. Sine\n");
    printf("9. Cosine\n");
    printf("10. Tangent\n");
    printf("----------------------------\n");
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
    if (b != 0) {
        printf("Result: %.2lf\n", a / b);
    } else {
        printf("Error! Division by zero.\n");
    }
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void squareRoot() {
    double number;
    printf("Enter a number: ");
    scanf("%lf", &number);
    if (number >= 0) {
        printf("Result: %.2lf\n", sqrt(number));
    } else {
        printf("Error! Cannot compute square root of a negative number.\n");
    }
}

void logBase10() {
    double number;
    printf("Enter a number: ");
    scanf("%lf", &number);
    if (number > 0) {
        printf("Result: %.2lf\n", log10(number));
    } else {
        printf("Error! Logarithm of non-positive number is undefined.\n");
    }
}

void sine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    printf("Result: %.2lf\n", sin(angle * M_PI / 180.0));
}

void cosine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    printf("Result: %.2lf\n", cos(angle * M_PI / 180.0));
}

void tangent() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    printf("Result: %.2lf\n", tan(angle * M_PI / 180.0));
}