//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: energetic
// Welcome to the world of scientific calculations! Brace yourself for an electrifying journey!

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A symphony of mathematical functions, each a virtuoso in its own right!
double add(double a, double b) { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double divide(double a, double b) { return a / b; }
double power(double a, double b) { return pow(a, b); }
double squareRoot(double a) { return sqrt(a); }
double absolute(double a) { return abs(a); }
double sine(double a) { return sin(a); }
double cosine(double a) { return cos(a); }
double tangent(double a) { return tan(a); }

// The maestro of mathematics, orchestrating the calculations flawlessly!
char menu() {
    char choice;
    printf("Welcome to the Scientific Calculator!\n");
    printf("----------------------------------\n");
    printf("1. Addition (+) - Ignite the fusion of numbers!\n");
    printf("2. Subtraction (-) - Unleash the power of negative exploration!\n");
    printf("3. Multiplication (*) - Witness the dance of digits!\n");
    printf("4. Division (/) - Embark on a journey of precision!\n");
    printf("5. Power (^) - Ascend to new heights of exponentiation!\n");
    printf("6. Square Root (√) - Delve into the depths of radicality!\n");
    printf("7. Absolute Value (|) - Embrace the purity of numbers!\n");
    printf("8. Sine (sin) - Paint the canvas of trigonometry!\n");
    printf("9. Cosine (cos) - Explore the rhythm of circular functions!\n");
    printf("10. Tangent (tan) - Tame the untamed slopes!\n");
    printf("0. Exit - Bid farewell to the realm of mathematics!\n");
    printf("\nChoice: ");
    scanf(" %c", &choice);
    return choice;
}

// The grand finale, where the magic of mathematics unfolds!
int main() {
    // Set the stage for mathematical adventures!
    double num1, num2, result;
    char choice;

    // Loop through the enchanting world of calculations!
    do {
        choice = menu();

        // Decipher the user's mathematical desires!
        switch (choice) {
            case '1':
                printf("Enter two numbers to add: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case '2':
                printf("Enter two numbers to subtract (minuend - subtrahend): ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case '3':
                printf("Enter two numbers to multiply: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case '4':
                printf("Enter two numbers to divide (dividend / divisor): ");
                scanf("%lf %lf", &num1, &num2);
                if (num2 == 0) {
                    printf("Division by zero is undefined. Please choose other numbers.\n");
                } else {
                    result = divide(num1, num2);
                    printf("Result: %.2lf\n", result);
                }
                break;
            case '5':
                printf("Enter a number and its exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case '6':
                printf("Enter a number to find its square root: ");
                scanf("%lf", &num1);
                if (num1 < 0) {
                    printf("Square root of negative numbers is undefined. Please choose a non-negative number.\n");
                } else {
                    result = squareRoot(num1);
                    printf("Result: %.2lf\n", result);
                }
                break;
            case '7':
                printf("Enter a number to find its absolute value: ");
                scanf("%lf", &num1);
                result = absolute(num1);
                printf("Result: %.2lf\n", result);
                break;
            case '8':
                printf("Enter an angle in radians to find its sine: ");
                scanf("%lf", &num1);
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case '9':
                printf("Enter an angle in radians to find its cosine: ");
                scanf("%lf", &num1);
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case '10':
                printf("Enter an angle in radians to find its tangent: ");
                scanf("%lf", &num1);
                if (cos(num1) == 0) {
                    printf("Tangent is undefined for this angle (cos(x) = 0). Please choose a different angle.\n");
                } else {
                    result = tangent(num1);
                    printf("Result: %.2lf\n", result);
                }
                break;
            case '0':
                printf("Farewell, dear explorer! May your mathematical adventures continue to soar!\n");
                break;
            default:
                printf("Invalid choice. Please select a valid option from the menu.\n");
        }
    } while (choice != '0');

    return 0;
}