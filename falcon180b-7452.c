//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int choice;
    double num1, num2, result;

    printf("Welcome to the Math Exercise Program!\n\n");
    printf("Please choose an operation:\n");
    printf("1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Square root\n6. Power\n7. Factorial\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter two numbers to add:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 + num2;
            printf("The result is: %lf\n", result);
            break;
        case 2:
            printf("Enter two numbers to subtract:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 - num2;
            printf("The result is: %lf\n", result);
            break;
        case 3:
            printf("Enter two numbers to multiply:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 * num2;
            printf("The result is: %lf\n", result);
            break;
        case 4:
            printf("Enter two numbers to divide:\n");
            scanf("%lf %lf", &num1, &num2);
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
            } else {
                result = num1 / num2;
                printf("The result is: %lf\n", result);
            }
            break;
        case 5:
            printf("Enter a number to find the square root of:\n");
            scanf("%lf", &num1);
            result = sqrt(num1);
            printf("The square root of %lf is: %lf\n", num1, result);
            break;
        case 6:
            printf("Enter two numbers to raise the first to the power of the second:\n");
            scanf("%lf %lf", &num1, &num2);
            result = pow(num1, num2);
            printf("The result is: %lf\n", result);
            break;
        case 7:
            printf("Enter a number to find the factorial of:\n");
            scanf("%d", &num1);
            result = tgamma(num1 + 1);
            printf("The factorial of %d is: %lf\n", num1, result);
            break;
        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}