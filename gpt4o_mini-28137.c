//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void add();
void subtract();
void multiply();
void divide();
void power();
void square_root();
void logarithm();
void sine();
void cosine();
void tangent();
void display_menu();

typedef void (*func_ptr)();

func_ptr operations[] = {
    add,
    subtract,
    multiply,
    divide,
    power,
    square_root,
    logarithm,
    sine,
    cosine,
    tangent
};

int main() {
    int choice;
    while (1) {
        display_menu();
        printf("Enter your choice (1-10), or 0 to exit: ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }
        
        if (choice < 1 || choice > 10) {
            printf("Invalid choice. Please try again.\n\n");
        } else {
            operations[choice - 1]();
        }       
    }
    return 0;
}

void display_menu() {
    printf("\n=== SC Scientific Calculator ===\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Logarithm\n");
    printf("8. Sine\n");
    printf("9. Cosine\n");
    printf("10. Tangent\n");
}

void add() {
    double a, b;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n\n", a + b);
}

void subtract() {
    double a, b;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n\n", a - b);
}

void multiply() {
    double a, b;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n\n", a * b);
}

void divide() {
    double a, b;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &a, &b);
    if (b != 0) {
        printf("Result: %.2lf\n\n", a / b);
    } else {
        printf("Error: Division by zero!\n\n");
    }
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n\n", pow(base, exponent));
}

void square_root() {
    double number;
    printf("Enter a number: ");
    scanf("%lf", &number);
    if (number < 0) {
        printf("Error: Cannot take square root of a negative number!\n\n");
    } else {
        printf("Result: %.2lf\n\n", sqrt(number));
    }
}

void logarithm() {
    double number;
    printf("Enter a number: ");
    scanf("%lf", &number);
    if (number <= 0) {
        printf("Error: Logarithm of non-positive numbers is undefined!\n\n");
    } else {
        printf("Result: %.2lf\n\n", log(number));
    }
}

void sine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180); // Convert to radians
    printf("Result: %.2lf\n\n", sin(angle));
}

void cosine() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180); // Convert to radians
    printf("Result: %.2lf\n\n", cos(angle));
}

void tangent() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180); // Convert to radians
    printf("Result: %.2lf\n\n", tan(angle));
}