//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void add();
void subtract();
void multiply();
void divide();
void sine();
void cosine();
void tangent();
void logarithm();
void power();
void display_menu();

int main() {
    int choice;

    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add(); break;
            case 2: subtract(); break;
            case 3: multiply(); break;
            case 4: divide(); break;
            case 5: sine(); break;
            case 6: cosine(); break;
            case 7: tangent(); break;
            case 8: logarithm(); break;
            case 9: power(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void display_menu() {
    printf("\n=== Scientific Calculator ===\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Sine\n");
    printf("6. Cosine\n");
    printf("7. Tangent\n");
    printf("8. Logarithm\n");
    printf("9. Power\n");
    printf("0. Exit\n");
}

void add() {
    double a, b;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %lf\n", a + b);
}

void subtract() {
    double a, b;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %lf\n", a - b);
}

void multiply() {
    double a, b;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %lf\n", a * b);
}

void divide() {
    double a, b;
    printf("Enter two numbers to divide: ");
    scanf("%lf %lf", &a, &b);
    if (b != 0) {
        printf("Result: %lf\n", a / b);
    } else {
        printf("Error: Division by zero!\n");
    }
}

void sine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    double radians = angle * (M_PI / 180.0);
    printf("Sine(%lf°) = %lf\n", angle, sin(radians));
}

void cosine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    double radians = angle * (M_PI / 180.0);
    printf("Cosine(%lf°) = %lf\n", angle, cos(radians));
}

void tangent() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    double radians = angle * (M_PI / 180.0);
    printf("Tangent(%lf°) = %lf\n", angle, tan(radians));
}

void logarithm() {
    double a;
    printf("Enter a number for logarithm (base 10): ");
    scanf("%lf", &a);
    if (a > 0) {
        printf("Log10(%lf) = %lf\n", a, log10(a));
    } else {
        printf("Error: Logarithm of non-positive number!\n");
    }
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %lf\n", pow(base, exponent));
}