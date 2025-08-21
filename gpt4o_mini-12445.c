//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void display_menu() {
    printf("\n");
    printf("*******************************\n");
    printf("     Scientific Calculator      \n");
    printf("*******************************\n");
    printf("Please choose an operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Exponentiation (^)\n");
    printf("6. Square Root (√)\n");
    printf("7. Sine (sin)\n");
    printf("8. Cosine (cos)\n");
    printf("9. Tangent (tan)\n");
    printf("0. Exit\n");
    printf("*******************************\n");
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
    if (b != 0) {
        return a / b;
    } else {
        printf("Error: Division by zero!\n");
        return 0;
    }
}

double exponentiate(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if (a >= 0) {
        return sqrt(a);
    } else {
        printf("Error: Square root of negative number!\n");
        return 0;
    }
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
    double num1, num2;
    
    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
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
                printf("Result: %.2lf\n", divide(num1, num2));
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", exponentiate(num1, num2));
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", square_root(num1));
                break;
            case 7:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", sine(num1));
                break;
            case 8:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", cosine(num1));
                break;
            case 9:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", tangent(num1));
                break;
            case 0:
                printf("Exiting the calculator. Thank you for using it!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);

    return 0;
}