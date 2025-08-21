//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\nScientific Calculator Menu:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square\n");
    printf("6. Square Root\n");
    printf("7. Power\n");
    printf("8. Logarithm\n");
    printf("9. Sine\n");
    printf("10. Cosine\n");
    printf("11. Tangent\n");
    printf("12. Exit\n");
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
    if(b != 0) {
        return a / b;
    } else {
        printf("Error: Division by zero!\n");
        return NAN; // Return Not A Number
    }
}

double square(double a) {
    return a * a;
}

double squareRoot(double a) {
    if (a >= 0) {
        return sqrt(a);
    } else {
        printf("Error: Negative input for square root!\n");
        return NAN;
    }
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double logarithm(double value) {
    if (value > 0) {
        return log(value);
    } else {
        printf("Error: Logarithm of non-positive number!\n");
        return NAN;
    }
}

double sine(double degrees) {
    double radians = degrees * (M_PI / 180.0);
    return sin(radians);
}

double cosine(double degrees) {
    double radians = degrees * (M_PI / 180.0);
    return cos(radians);
}

double tangent(double degrees) {
    double radians = degrees * (M_PI / 180.0);
    return tan(radians);
}

int main() {
    int choice;
    double num1, num2, result;

    while(1) {
        displayMenu();
        printf("Select an option: ");
        scanf("%d", &choice);

        if(choice == 12) {
            printf("Exiting the calculator. Thank you!\n");
            break;
        }

        switch(choice) {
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
                printf("Result: %.2lf\n", result);
                break;

            case 5:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = square(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = squareRoot(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 7:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 8:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 9:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 10:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;

            case 11:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;

            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}