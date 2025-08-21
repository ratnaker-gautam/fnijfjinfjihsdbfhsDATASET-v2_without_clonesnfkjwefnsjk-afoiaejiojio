//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n*** Scientific Calculator ***\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Sine\n");
    printf("6. Cosine\n");
    printf("7. Logarithm (base 10)\n");
    printf("8. Power\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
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
    if (b == 0) {
        printf("Error: Division by zero!\n");
    } else {
        printf("Result: %.2lf\n", a / b);
    }
}

void sine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0); // Convert to radians
    printf("Result: %.2lf\n", sin(angle));
}

void cosine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0); // Convert to radians
    printf("Result: %.2lf\n", cos(angle));
}

void logarithm() {
    double value;
    printf("Enter a number: ");
    scanf("%lf", &value);
    if (value <= 0) {
        printf("Error: Logarithm undefined for non-positive values!\n");
    } else {
        printf("Result: %.2lf\n", log10(value));
    }
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

int main() {
    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add();
                break;
            case 2:
                subtract();
                break;
            case 3:
                multiply();
                break;
            case 4:
                divide();
                break;
            case 5:
                sine();
                break;
            case 6:
                cosine();
                break;
            case 7:
                logarithm();
                break;
            case 8:
                power();
                break;
            case 0:
                printf("Exiting the calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}