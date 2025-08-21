//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void display_menu() {
    printf("\n===== RETRO SCIENTIFIC CALCULATOR =====\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (sqrt)\n");
    printf("7. Sine (sin)\n");
    printf("8. Cosine (cos)\n");
    printf("9. Tangent (tan)\n");
    printf("10. Exit\n");
    printf("========================================\n");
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
        printf("Error: Division by zero!\n");
    }
}

void power() {
    double base, exp;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exp);
    printf("Result: %.2lf\n", pow(base, exp));
}

void square_root() {
    double num;
    printf("Enter a number: ");
    scanf("%lf", &num);
    if (num >= 0) {
        printf("Result: %.2lf\n", sqrt(num));
    } else {
        printf("Error: Negative number!\n");
    }
}

void sine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0); // Convert degrees to radians
    printf("Result: %.2lf\n", sin(angle));
}

void cosine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0); // Convert degrees to radians
    printf("Result: %.2lf\n", cos(angle));
}

void tangent() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0); // Convert degrees to radians
    printf("Result: %.2lf\n", tan(angle));
}

int main() {
    int choice;

    while (1) {
        display_menu();
        printf("Choose an operation (1-10): ");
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
                power();
                break;
            case 6:
                square_root();
                break;
            case 7:
                sine();
                break;
            case 8:
                cosine();
                break;
            case 9:
                tangent();
                break;
            case 10:
                printf("Exiting... Thank you for using Retro Calculator!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}