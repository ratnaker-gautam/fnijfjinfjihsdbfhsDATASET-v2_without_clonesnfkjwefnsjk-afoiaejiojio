//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: sophisticated
#include <stdio.h>
#include <math.h>

// Function declarations
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double squareRoot(double a);
double power(double base, double exponent);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);
void clearBuffer();

int main() {
    int choice;
    double num1, num2, result;
    char cont;

    do {
        displayMenu();
        printf("Enter your choice (1-10): ");
        scanf("%d", &choice);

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
                    printf("Error: Division by zero!\n");
                }
                break;
            case 5:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = squareRoot(num1);
                if (num1 >= 0) {
                    printf("Result: %.2lf\n", result);
                } else {
                    printf("Error: Negative input for square root!\n");
                }
                break;
            case 6:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = sine(num1 * (M_PI / 180)); // Convert to radians
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = cosine(num1 * (M_PI / 180)); // Convert to radians
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = tangent(num1 * (M_PI / 180)); // Convert to radians
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                printf("Exiting the calculator...\n");
                break;
            default:
                printf("Invalid choice! Please enter a number between 1 and 10.\n");
        }
        
        if (choice != 10) {
            printf("Do you want to perform another calculation? (y/n): ");
            clearBuffer();
            scanf("%c", &cont);
        } else {
            cont = 'n';
        }
    } while (cont == 'y' || cont == 'Y');

    return 0;
}

// Function definitions
void displayMenu() {
    printf("\n----- Scientific Calculator -----\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Exit\n");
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

double squareRoot(double a) {
    return sqrt(a);
}

double power(double base, double exponent) {
    return pow(base, exponent);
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

void clearBuffer() {
    while (getchar() != '\n'); // Clear input buffer
}