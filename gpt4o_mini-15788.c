//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT 100

void clear_input_buffer() {
    while (getchar() != '\n');
}

void display_menu() {
    printf("Scientific Calculator\n");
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
        printf("Error: Division by zero\n");
        return NAN;
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root\n");
        return NAN;
    }
    return sqrt(a);
}

double sine(double angle) {
    return sin(angle * (M_PI / 180.0)); // Convert degrees to radians
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180.0)); // Convert degrees to radians
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180.0)); // Convert degrees to radians
}

void handle_operation(int choice) {
    double a, b, result;
    
    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = add(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = subtract(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = multiply(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = divide(a, b);
            if (!isnan(result)) {
                printf("Result: %.2lf\n", result);
            }
            break;
        case 5:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &a, &b);
            result = power(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 6:
            printf("Enter a number: ");
            scanf("%lf", &a);
            result = square_root(a);
            if (!isnan(result)) {
                printf("Result: %.2lf\n", result);
            }
            break;
        case 7:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &a);
            result = sine(a);
            printf("Result: %.2lf\n", result);
            break;
        case 8:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &a);
            result = cosine(a);
            printf("Result: %.2lf\n", result);
            break;
        case 9:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &a);
            result = tangent(a);
            printf("Result: %.2lf\n", result);
            break;
        case 0:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid option. Please try again.\n");
            break;
    }
}

int main() {
    int choice;

    while (1) {
        display_menu();
        scanf("%d", &choice);
        clear_input_buffer(); // clear any trailing newline from the buffer
        handle_operation(choice);
    }

    return 0;
}