//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void display_menu() {
    printf("\nWelcome to the Scientific Calculator\n");
    printf("-------------------------------------\n");
    printf("1. Addition (a + b)\n");
    printf("2. Subtraction (a - b)\n");
    printf("3. Multiplication (a * b)\n");
    printf("4. Division (a / b)\n");
    printf("5. Power (a ^ b)\n");
    printf("6. Square root (sqrt a)\n");
    printf("7. Sine (sin a)\n");
    printf("8. Cosine (cos a)\n");
    printf("9. Tangent (tan a)\n");
    printf("10. Logarithm (log a)\n");
    printf("0. Exit\n");
    printf("Select an operation: ");
}

double perform_operation(int choice) {
    double a, b, result;

    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = a + b;
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = a - b;
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = a * b;
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            if (b == 0) {
                printf("Error: Division by zero!\n");
                return NAN; // Not a Number
            }
            result = a / b;
            break;
        case 5:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &a, &b);
            result = pow(a, b);
            break;
        case 6:
            printf("Enter a number: ");
            scanf("%lf", &a);
            if (a < 0) {
                printf("Error: Cannot take square root of a negative number!\n");
                return NAN;
            }
            result = sqrt(a);
            break;
        case 7:
            printf("Enter an angle in radians: ");
            scanf("%lf", &a);
            result = sin(a);
            break;
        case 8:
            printf("Enter an angle in radians: ");
            scanf("%lf", &a);
            result = cos(a);
            break;
        case 9:
            printf("Enter an angle in radians: ");
            scanf("%lf", &a);
            result = tan(a);
            break;
        case 10:
            printf("Enter a number: ");
            scanf("%lf", &a);
            if (a <= 0) {
                printf("Error: Logarithm of non-positive numbers is undefined!\n");
                return NAN;
            }
            result = log(a);
            break;
        default:
            printf("Invalid option!\n");
            return NAN; // Not a Number
    }
    
    printf("Result: %.2lf\n", result);
    return result;
}

int main() {
    int choice;

    while (1) {
        display_menu();
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Thank you for using the Scientific Calculator. Goodbye!\n");
            break;
        }

        perform_operation(choice);
    }

    return 0;
}