//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void menu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double square_root(double a);
double sin_deg(double angle);
double cos_deg(double angle);
double tan_deg(double angle);
double log_base(double a, double base);

int main() {
    double a, b, res;
    int choice;

    do {
        menu();
        printf("Choose an operation (1-10 or 0 to exit): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                res = add(a, b);
                printf("Sum: %.2lf\n", res);
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                res = subtract(a, b);
                printf("Difference: %.2lf\n", res);
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                res = multiply(a, b);
                printf("Product: %.2lf\n", res);
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                if(b != 0) {
                    res = divide(a, b);
                    printf("Quotient: %.2lf\n", res);
                } else {
                    printf("Error: Division by Zero!\n");
                }
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &a, &b);
                res = power(a, b);
                printf("Result: %.2lf\n", res);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%lf", &a);
                if(a >= 0) {
                    res = square_root(a);
                    printf("Square Root: %.2lf\n", res);
                } else {
                    printf("Error: Negative input!\n");
                }
                break;

            case 7:
                printf("Enter angle (in degrees): ");
                scanf("%lf", &a);
                res = sin_deg(a);
                printf("Sine: %.2lf\n", res);
                break;

            case 8:
                printf("Enter angle (in degrees): ");
                scanf("%lf", &a);
                res = cos_deg(a);
                printf("Cosine: %.2lf\n", res);
                break;

            case 9:
                printf("Enter angle (in degrees): ");
                scanf("%lf", &a);
                res = tan_deg(a);
                printf("Tangent: %.2lf\n", res);
                break;

            case 10:
                printf("Enter a number and base for logarithm: ");
                scanf("%lf %lf", &a, &b);
                if(a > 0 && b > 1) {
                    res = log_base(a, b);
                    printf("Logarithm: %.2lf\n", res);
                } else {
                    printf("Error: Invalid input for logarithm!\n");
                }
                break;

            case 0:
                printf("Exiting... Thank you!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void menu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine (Degrees)\n");
    printf("8. Cosine (Degrees)\n");
    printf("9. Tangent (Degrees)\n");
    printf("10. Logarithm\n");
    printf("-----------------------------\n");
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
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double square_root(double a) {
    return sqrt(a);
}

double sin_deg(double angle) {
    return sin(angle * M_PI / 180.0);
}

double cos_deg(double angle) {
    return cos(angle * M_PI / 180.0);
}

double tan_deg(double angle) {
    return tan(angle * M_PI / 180.0);
}

double log_base(double a, double base) {
    return log(a) / log(base);
}