//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

void displayMenu() {
    printf("\n------ C Scientific Calculator ------\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power (x^y)\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm (base 10)\n");
    printf("11. Exponential (e^x)\n");
    printf("12. Exit\n");
    printf("-------------------------------------\n");
}

double getNumber() {
    double inputValue;
    printf("Enter a number: ");
    while (scanf("%lf", &inputValue) != 1) {
        printf("Invalid input! Please enter a valid number: ");
        while(getchar() != '\n'); // Clear the input buffer
    }
    return inputValue;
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
        printf("Error! Division by zero.\n");
        exit(EXIT_FAILURE);
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double num) {
    if (num < 0) {
        printf("Error! Square root of negative number is not real.\n");
        exit(EXIT_FAILURE);
    }
    return sqrt(num);
}

double sine(double angle) {
    return sin(angle * PI / 180.0); // Convert to radians
}

double cosine(double angle) {
    return cos(angle * PI / 180.0); // Convert to radians
}

double tangent(double angle) {
    return tan(angle * PI / 180.0); // Convert to radians
}

double logarithm(double num) {
    if (num <= 0) {
        printf("Error! Logarithm of non-positive numbers is undefined.\n");
        exit(EXIT_FAILURE);
    }
    return log10(num);
}

double exponential(double num) {
    return exp(num);
}

int main() {
    int choice;
    double num1, num2, result;

    do {
        displayMenu();
        printf("Select an operation (1-12): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                num1 = getNumber();
                num2 = getNumber();
                result = add(num1, num2);
                printf("Result: %.8lf\n", result);
                break;
            case 2:
                num1 = getNumber();
                num2 = getNumber();
                result = subtract(num1, num2);
                printf("Result: %.8lf\n", result);
                break;
            case 3:
                num1 = getNumber();
                num2 = getNumber();
                result = multiply(num1, num2);
                printf("Result: %.8lf\n", result);
                break;
            case 4:
                num1 = getNumber();
                num2 = getNumber();
                result = divide(num1, num2);
                printf("Result: %.8lf\n", result);
                break;
            case 5:
                num1 = getNumber();
                num2 = getNumber();
                result = power(num1, num2);
                printf("Result: %.8lf\n", result);
                break;
            case 6:
                num1 = getNumber();
                result = squareRoot(num1);
                printf("Result: %.8lf\n", result);
                break;
            case 7:
                num1 = getNumber();
                result = sine(num1);
                printf("Result: %.8lf\n", result);
                break;
            case 8:
                num1 = getNumber();
                result = cosine(num1);
                printf("Result: %.8lf\n", result);
                break;
            case 9:
                num1 = getNumber();
                result = tangent(num1);
                printf("Result: %.8lf\n", result);
                break;
            case 10:
                num1 = getNumber();
                result = logarithm(num1);
                printf("Result: %.8lf\n", result);
                break;
            case 11:
                num1 = getNumber();
                result = exponential(num1);
                printf("Result: %.8lf\n", result);
                break;
            case 12:
                printf("Exiting... Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please choose between 1 to 12.\n");
        }
    } while (choice != 12);

    return 0;
}