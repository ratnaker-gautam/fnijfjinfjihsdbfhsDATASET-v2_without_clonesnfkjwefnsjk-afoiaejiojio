//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\nWelcome to the Curiously Clever C Scientific Calculator!\n");
    printf("Please choose an option:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power (x^y)\n");
    printf("6. Square Root\n");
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
    if(b != 0) {
        return a / b;
    } else {
        printf("Error: Division by zero is undefined!\n");
        return 0;
    }
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if(a < 0) {
        printf("Error: Cannot take the square root of a negative number!\n");
        return 0;
    }
    return sqrt(a);
}

double sine(double angle) {
    return sin(angle * M_PI / 180.0); // Convert angle to radians
}

double cosine(double angle) {
    return cos(angle * M_PI / 180.0); // Convert angle to radians
}

double tangent(double angle) {
    return tan(angle * M_PI / 180.0); // Convert angle to radians
}

int main() {
    int choice;
    double num1, num2, result;

    while(1) {
        displayMenu();
        printf("Enter your choice (1-10): ");
        scanf("%d", &choice);
        
        if(choice == 10) {
            printf("Thank you for using our Curiously Clever Calculator! Goodbye!\n");
            break;
        }

        switch(choice) {
            case 1:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = add(num1, num2);
                printf("Result: %.2lf + %.2lf = %.2lf\n", num1, num2, result);
                break;
                
            case 2:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf - %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 3:
                printf("Enter first number: ");
                scanf("%lf", &num1);
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf * %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 4:
                printf("Enter numerator: ");
                scanf("%lf", &num1);
                printf("Enter denominator: ");
                scanf("%lf", &num2);
                result = divide(num1, num2);
                if (num2 != 0) {
                    printf("Result: %.2lf / %.2lf = %.2lf\n", num1, num2, result);
                }
                break;

            case 5:
                printf("Enter base: ");
                scanf("%lf", &num1);
                printf("Enter exponent: ");
                scanf("%lf", &num2);
                result = power(num1, num2);
                printf("Result: %.2lf ^ %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 6:
                printf("Enter number: ");
                scanf("%lf", &num1);
                result = squareRoot(num1);
                if (num1 >= 0) {
                    printf("Result: sqrt(%.2lf) = %.2lf\n", num1, result);
                }
                break;

            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = sine(num1);
                printf("Result: sin(%.2lf degrees) = %.2lf\n", num1, result);
                break;

            case 8:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = cosine(num1);
                printf("Result: cos(%.2lf degrees) = %.2lf\n", num1, result);
                break;

            case 9:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = tangent(num1);
                printf("Result: tan(%.2lf degrees) = %.2lf\n", num1, result);
                break;

            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    }
    
    return 0;
}