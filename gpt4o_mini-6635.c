//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT 100

void display_menu() {
    printf("\nWelcome to the C Scientific Calculator!\n");
    printf("Please choose an operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (sqrt)\n");
    printf("7. Sine (sin)\n");
    printf("8. Cosine (cos)\n");
    printf("9. Tangent (tan)\n");
    printf("0. Exit\n");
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
    if(b == 0) {
        printf("Error: Division by zero!\n");
        return 0;
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if(a < 0) {
        printf("Error: Cannot take the square root of a negative number!\n");
        return 0;
    }
    return sqrt(a);
}

double sine(double angle) {
    return sin(angle * M_PI / 180);
}

double cosine(double angle) {
    return cos(angle * M_PI / 180);
}

double tangent(double angle) {
    return tan(angle * M_PI / 180);
}

void get_input(double *a, double *b, int operation) {
    printf("Enter first number: ");
    scanf("%lf", a);
    if (operation < 6) { // operations that need a second number
        printf("Enter second number: ");
        scanf("%lf", b);
    }
}

void calculate(int choice) {
    double a, b, result;

    switch(choice) {
        case 1: get_input(&a, &b, choice);
                result = add(a, b);
                printf("Result: %.2lf\n", result); break;
        case 2: get_input(&a, &b, choice);
                result = subtract(a, b);
                printf("Result: %.2lf\n", result); break;
        case 3: get_input(&a, &b, choice);
                result = multiply(a, b);
                printf("Result: %.2lf\n", result); break;
        case 4: get_input(&a, &b, choice);
                result = divide(a, b);
                if (b != 0) printf("Result: %.2lf\n", result); break;
        case 5: printf("Enter base: ");
                scanf("%lf", &a);
                printf("Enter exponent: ");
                scanf("%lf", &b);
                result = power(a, b);
                printf("Result: %.2lf\n", result); break;
        case 6: printf("Enter number for square root: ");
                scanf("%lf", &a);
                result = square_root(a);
                if (a >= 0) printf("Result: %.2lf\n", result); break;
        case 7: printf("Enter angle in degrees for sine: ");
                scanf("%lf", &a);
                result = sine(a);
                printf("Result: %.2lf\n", result); break;
        case 8: printf("Enter angle in degrees for cosine: ");
                scanf("%lf", &a);
                result = cosine(a);
                printf("Result: %.2lf\n", result); break;
        case 9: printf("Enter angle in degrees for tangent: ");
                scanf("%lf", &a);
                result = tangent(a);
                printf("Result: %.2lf\n", result); break;
        case 0: printf("Exiting the calculator. Goodbye!\n"); break;
        default: printf("Invalid choice! Please try again.\n"); break;
    }
}

int main() {
    int choice;

    do {
        display_menu();
        printf("Your choice: ");
        scanf("%d", &choice);
        if (choice != 0) {
            calculate(choice);
        }
    } while (choice != 0);

    return 0;
}