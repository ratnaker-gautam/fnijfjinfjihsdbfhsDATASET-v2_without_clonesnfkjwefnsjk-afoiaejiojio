//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BUFFER_SIZE 100

void display_menu() {
    printf("\nScientific Calculator Menu:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm\n");
    printf("11. Exit\n");
    printf("Select an option (1-11): ");
}

void clear_input_buffer() {
    while(getchar() != '\n');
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
        return NAN;
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if (a < 0) {
        printf("Error: Cannot compute square root of a negative number!\n");
        return NAN;
    }
    return sqrt(a);
}

double sine(double a) {
    return sin(a);
}

double cosine(double a) {
    return cos(a);
}

double tangent(double a) {
    return tan(a);
}

double logarithm(double a) {
    if (a <= 0) {
        printf("Error: Logarithm of non-positive numbers is undefined!\n");
        return NAN;
    }
    return log(a);
}

int main() {
    int option;
    double num1, num2, result;

    do {
        display_menu();
        if (scanf("%d", &option) != 1 || option < 1 || option > 11) {
            clear_input_buffer();
            printf("Invalid option. Please try again.\n");
            continue;
        }
        clear_input_buffer();

        switch(option) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = divide(num1, num2);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = square_root(num1);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            case 7:
                printf("Enter an angle in radians: ");
                scanf("%lf", &num1);
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 8:
                printf("Enter an angle in radians: ");
                scanf("%lf", &num1);
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 9:
                printf("Enter an angle in radians: ");
                scanf("%lf", &num1);
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 10:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            case 11:
                printf("Exiting the calculator. Goodbye!\n");
                break;

            default:
                printf("Invalid option! Please try again.\n");
                break;
        }
    } while (option != 11);

    return 0;
}