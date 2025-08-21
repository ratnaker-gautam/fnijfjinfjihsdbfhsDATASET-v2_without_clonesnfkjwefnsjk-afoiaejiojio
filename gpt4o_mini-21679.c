//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: curious
#include <stdio.h>
#include <math.h>

void printMenu() {
    printf("\n==============================\n");
    printf(" Welcome to the Scientific Calculator! \n");
    printf("==============================\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Factorial\n");
    printf("8. Sine\n");
    printf("9. Cosine\n");
    printf("10. Tangent\n");
    printf("11. Quit\n");
    printf("==============================\n");
    printf("Choose an operation: ");
}

double factorial(int n) {
    if (n < 0) {
        printf("Factorial of a negative number doesn't exist.\n");
        return -1;
    }
    return (n == 0 || n == 1) ? 1 : n * factorial(n - 1);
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
        printf("Error: Division by zero.\n");
        return -1;
    }
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double squareRoot(double x) {
    if (x < 0) {
        printf("Error: Negative input for square root.\n");
        return -1;
    }
    return sqrt(x);
}

double sine(double angle) {
    return sin(angle);
}

double cosine(double angle) {
    return cos(angle);
}

double tangent(double angle) {
    return tan(angle);
}

int main() {
    int choice;
    double num1, num2;
    
    while (1) {
        printMenu();
        scanf("%d", &choice);

        if (choice == 11) {
            printf("Thank you for using the Scientific Calculator. Goodbye!\n");
            break;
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
                if (num2 != 0)
                    printf("Result: %.2lf\n", divide(num1, num2));
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;

            case 6:
                printf("Enter number: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", squareRoot(num1));
                break;

            case 7:
                printf("Enter a non-negative integer for factorial: ");
                scanf("%lf", &num1);
                printf("Result: %.0lf\n", factorial((int)num1));
                break;

            case 8:
                printf("Enter angle in radians: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", sine(num1));
                break;

            case 9:
                printf("Enter angle in radians: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", cosine(num1));
                break;

            case 10:
                printf("Enter angle in radians: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", tangent(num1));
                break;

            default:
                printf("Invalid choice. Please select again.\n");
                break;
        }
    }

    return 0;
}