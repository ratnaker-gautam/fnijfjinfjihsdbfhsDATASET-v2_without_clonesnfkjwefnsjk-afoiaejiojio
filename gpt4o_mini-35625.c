//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

void display_menu() {
    printf("\n*** Scientific Calculator ***\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Exit\n");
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
    if (b != 0) {
        return a / b;
    } else {
        printf("Error: Division by zero!\n");
        return 0;
    }
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double value) {
    if (value < 0) {
        printf("Error: Cannot compute square root of a negative number!\n");
        return 0;
    }
    return sqrt(value);
}

double sine(double angle) {
    angle = angle * (M_PI / 180); // Convert to radians
    return sin(angle);
}

double cosine(double angle) {
    angle = angle * (M_PI / 180); // Convert to radians
    return cos(angle);
}

double tangent(double angle) {
    angle = angle * (M_PI / 180); // Convert to radians
    return tan(angle);
}

void perform_calculation(int choice) {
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
            if (b != 0) printf("Result: %.2lf\n", result);
            break;
        case 5:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &a, &b);
            result = power(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 6:
            printf("Enter number: ");
            scanf("%lf", &a);
            result = square_root(a);
            if (a >= 0) printf("Result: %.2lf\n", result);
            break;
        case 7:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = sine(a);
            printf("Result: %.2lf\n", result);
            break;
        case 8:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = cosine(a);
            printf("Result: %.2lf\n", result);
            break;
        case 9:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = tangent(a);
            printf("Result: %.2lf\n", result);
            break;
        case 10:
            printf("Exiting the calculator...\n");
            exit(0);
            break;
        default:
            printf("Invalid choice! Please try again.\n");
    }
}

int main() {
    int choice;

    while (1) {
        display_menu();
        scanf("%d", &choice);
        perform_calculation(choice);
    }

    return 0;
}