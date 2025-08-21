//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("------------------------------------------------\n");
    printf("          Welcome to the Happy Scientific Calculator!\n");
    printf("------------------------------------------------\n");
    printf("Please select an operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (a^b)\n");
    printf("6. Square Root (√a)\n");
    printf("7. Sine (sin a)\n");
    printf("8. Cosine (cos a)\n");
    printf("9. Tangent (tan a)\n");
    printf("10. Logarithm (log a)\n");
    printf("11. Exit\n");
    printf("------------------------------------------------\n");
}

float add(float a, float b) {
    return a + b;
}

float subtract(float a, float b) {
    return a - b;
}

float multiply(float a, float b) {
    return a * b;
}

float divide(float a, float b) {
    if (b == 0) {
        printf("Oops! Division by zero is not allowed 😅.\n");
        return 0; // Handling division by zero
    }
    return a / b;
}

float power(float base, float exponent) {
    return pow(base, exponent);
}

float squareRoot(float a) {
    if (a < 0) {
        printf("🧐 Can't take square root of a negative number!\n");
        return -1; // Indicate an error
    }
    return sqrt(a);
}

float sine(float a) {
    return sin(a * M_PI / 180);
}

float cosine(float a) {
    return cos(a * M_PI / 180);
}

float tangent(float a) {
    return tan(a * M_PI / 180);
}

float logarithm(float a) {
    if (a <= 0) {
        printf("🚫 Logarithm undefined for non-positive numbers!\n");
        return -1; // Indicate an error
    }
    return log10(a);
}

int main() {
    int choice;
    float num1, num2, result;

    while (1) {
        displayMenu();
        printf("Your choice: ");
        scanf("%d", &choice);

        if (choice == 11) {
            printf("Thank you for using the Happy Scientific Calculator! 😊\n");
            break;
        }
        
        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2f\n", result);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2f\n", result);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2f\n", result);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%f %f", &num1, &num2);
                result = divide(num1, num2);
                if (num2 != 0)
                    printf("Result: %.2f\n", result);
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%f %f", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2f\n", result);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%f", &num1);
                result = squareRoot(num1);
                if (result != -1)
                    printf("Result: %.2f\n", result);
                break;
            case 7:
                printf("Enter an angle in degrees: ");
                scanf("%f", &num1);
                result = sine(num1);
                printf("Result: %.2f\n", result);
                break;
            case 8:
                printf("Enter an angle in degrees: ");
                scanf("%f", &num1);
                result = cosine(num1);
                printf("Result: %.2f\n", result);
                break;
            case 9:
                printf("Enter an angle in degrees: ");
                scanf("%f", &num1);
                result = tangent(num1);
                printf("Result: %.2f\n", result);
                break;
            case 10:
                printf("Enter a number: ");
                scanf("%f", &num1);
                result = logarithm(num1);
                if (result != -1)
                    printf("Result: %.2f\n", result);
                break;
            default:
                printf("😕 Invalid choice! Please try again.\n");
                break;
        }
    }
    
    return 0;
}