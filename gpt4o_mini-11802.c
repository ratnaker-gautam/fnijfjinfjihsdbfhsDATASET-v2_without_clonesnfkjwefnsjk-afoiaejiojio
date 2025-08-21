//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: systematic
#include <stdio.h>
#include <math.h>

// Function declarations
void display_menu();
void perform_operation(int choice);
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double square_root(double number);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);

int main() {
    int choice;

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 9) {
            printf("Exiting... Thank you for using the calculator!\n");
            break;
        }

        perform_operation(choice);
    }

    return 0;
}

void display_menu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Exit\n");
}

void perform_operation(int choice) {
    double num1, num2, result;
    switch (choice) {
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
            if (num2 != 0) {
                result = divide(num1, num2);
                printf("Result: %.2lf\n", result);
            } else {
                printf("Error: Division by zero is not allowed.\n");
            }
            break;
        case 5:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &num1, &num2);
            result = power(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case 6:
            printf("Enter number: ");
            scanf("%lf", &num1);
            if (num1 >= 0) {
                result = square_root(num1);
                printf("Result: %.2lf\n", result);
            } else {
                printf("Error: Square root of negative number is not allowed.\n");
            }
            break;
        case 7:
            printf("Enter angle in degrees: ");
            scanf("%lf", &num1);
            result = sine(num1);
            printf("Result: %.2lf\n", result);
            break;
        case 8:
            printf("Enter angle in degrees: ");
            scanf("%lf", &num1);
            result = cosine(num1);
            printf("Result: %.2lf\n", result);
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }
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

double square_root(double number) {
    return sqrt(number);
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