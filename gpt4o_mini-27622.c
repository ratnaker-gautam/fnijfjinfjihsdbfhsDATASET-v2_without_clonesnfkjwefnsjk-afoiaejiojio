//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void clear_buffer() {
    while (getchar() != '\n');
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

void power() {
    double base, exp;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exp);
    printf("Result: %.2lf\n", pow(base, exp));
}

void square_root() {
    double a;
    printf("Enter a number: ");
    scanf("%lf", &a);
    if (a >= 0)
        printf("Result: %.2lf\n", sqrt(a));
    else
        printf("Error: Negative input!\n");
}

void sin_function() {
    double a;
    printf("Enter an angle in degrees: ");
    scanf("%lf", &a);
    a = a * (M_PI / 180.0); // degrees to radians
    printf("Result: %.2lf\n", sin(a));
}

void cos_function() {
    double a;
    printf("Enter an angle in degrees: ");
    scanf("%lf", &a);
    a = a * (M_PI / 180.0); // degrees to radians
    printf("Result: %.2lf\n", cos(a));
}

void tan_function() {
    double a;
    printf("Enter an angle in degrees: ");
    scanf("%lf", &a);
    a = a * (M_PI / 180.0); // degrees to radians
    printf("Result: %.2lf\n", tan(a));
}

void menu() {
    printf("\n-- C Scientific Calculator --\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("0. Exit\n");
    printf("Choose an operation: ");
}

int main() {
    int choice;

    while (1) {
        menu();
        if (scanf("%d", &choice) != 1) {
            clear_buffer();
            printf("Invalid input, please try again.\n");
            continue;
        }

        switch (choice) {
            case 1: add(); break;
            case 2: subtract(); break;
            case 3: multiply(); break;
            case 4: divide(); break;
            case 5: power(); break;
            case 6: square_root(); break;
            case 7: sin_function(); break;
            case 8: cos_function(); break;
            case 9: tan_function(); break;
            case 0: printf("Exiting the program.\n"); exit(0);
            default: printf("Invalid choice, try again.\n");
        }
    }
    return 0;
}