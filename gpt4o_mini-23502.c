//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void showMenu() {
    printf("\n*** Welcome to the Cheery Scientific Calculator! ***\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Exit\n");
    printf("Enter your choice (1-10): ");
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
        printf("Oops! Division by zero is not allowed.\n");
        return NAN;
    }
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Oops! Can't find the square root of a negative number.\n");
        return NAN;
    }
    return sqrt(a);
}

double sine(double angle) {
    return sin(angle * (M_PI / 180)); // Convert degree to radian
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180)); // Convert degree to radian
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180)); // Convert degree to radian
}

int main() {
    int choice;
    double num1, num2;
    
    printf("🎉 Hello! Let's do some calculations together! 🎉\n");

    while (1) {
        showMenu();
        scanf("%d", &choice);
        
        if (choice == 10) {
            printf("🎉 Thank you for using the Cheery Scientific Calculator! Bye-bye! 🎉\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers to add: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", add(num1, num2));
                break;
            case 2:
                printf("Enter two numbers to subtract: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;
            case 3:
                printf("Enter two numbers to multiply: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;
            case 4:
                printf("Enter two numbers to divide: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", divide(num1, num2));
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;
            case 6:
                printf("Enter a number to find its square root: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", squareRoot(num1));
                break;
            case 7:
                printf("Enter an angle in degrees to find the sine: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", sine(num1));
                break;
            case 8:
                printf("Enter an angle in degrees to find the cosine: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", cosine(num1));
                break;
            case 9:
                printf("Enter an angle in degrees to find the tangent: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", tangent(num1));
                break;
            default:
                printf("😲 That’s not a valid choice! Please try again.\n");
        }
        
        printf("\n💖 Let's keep calculating! 💖\n");
    }

    return 0;
}