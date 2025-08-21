//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Define the function prototypes
    double add(double, double);
    double subtract(double, double);
    double multiply(double, double);
    double divide(double, double);
    double power(double, double);
    double square_root(double);
    double sine(double);
    double cosine(double);
    double tangent(double);

    // Get the two numbers from the user
    printf("Enter the first number: ");
    double num1;
    scanf("%lf", &num1);

    printf("Enter the second number: ");
    double num2;
    scanf("%lf", &num2);

    // Display the menu of operations
    printf("Choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");

    // Get the user's choice
    int choice;
    scanf("%d", &choice);

    // Perform the selected operation
    double result;
    switch (choice) {
        case 1:
            result = add(num1, num2);
            break;
        case 2:
            result = subtract(num1, num2);
            break;
        case 3:
            result = multiply(num1, num2);
            break;
        case 4:
            result = divide(num1, num2);
            break;
        case 5:
            result = power(num1, num2);
            break;
        case 6:
            result = square_root(num1);
            break;
        case 7:
            result = sine(num1);
            break;
        case 8:
            result = cosine(num1);
            break;
        case 9:
            result = tangent(num1);
            break;
        default:
            printf("Invalid choice\n");
            return 1;
    }

    // Display the result
    printf("The result is: %lf\n", result);

    return 0;
}

// Define the function implementations
double add(double num1, double num2) {
    return num1 + num2;
}

double subtract(double num1, double num2) {
    return num1 - num2;
}

double multiply(double num1, double num2) {
    return num1 * num2;
}

double divide(double num1, double num2) {
    return num1 / num2;
}

double power(double num1, double num2) {
    return pow(num1, num2);
}

double square_root(double num) {
    return sqrt(num);
}

double sine(double num) {
    return sin(num);
}

double cosine(double num) {
    return cos(num);
}

double tangent(double num) {
    return tan(num);
}