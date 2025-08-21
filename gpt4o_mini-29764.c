//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BUF_SIZE 1024
#define EXIT_MSG "Exiting the calculator. Have a nice day!\n"

void display_menu() {
    printf("=== C Scientific Calculator ===\n");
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
    printf("==============================\n");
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

double square_root(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root!\n");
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

void clear_buffer() {
    char buffer[BUF_SIZE];
    fgets(buffer, BUF_SIZE, stdin);
}

int main() {
    int choice;
    double num1, num2;

    while (1) {
        display_menu();
        printf("Select an operation: ");
        if (scanf("%d", &choice) != 1) {
            clear_buffer();
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        
        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", add(num1, num2));
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", divide(num1, num2));
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", square_root(num1));
                break;
            case 7:
                printf("Enter angle (in degrees): ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", sine(num1));
                break;
            case 8:
                printf("Enter angle (in degrees): ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", cosine(num1));
                break;
            case 9:
                printf("Enter angle (in degrees): ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", tangent(num1));
                break;
            case 0:
                printf(EXIT_MSG);
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
        clear_buffer();
    }
    return 0;
}