//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    int choice;
    double num1, num2, result;

    printf("Welcome to the Math Calculator 3000!\n\n");
    printf("Please choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square root\n");
    printf("6. Power\n");
    printf("7. Logarithm\n");
    printf("8. Trigonometric functions\n");
    printf("9. Exponential functions\n");
    printf("10. Random number generator\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 + num2;
            printf("Result: %lf\n", result);
            break;
        case 2:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 - num2;
            printf("Result: %lf\n", result);
            break;
        case 3:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            result = num1 * num2;
            printf("Result: %lf\n", result);
            break;
        case 4:
            printf("Enter two numbers:\n");
            scanf("%lf %lf", &num1, &num2);
            if(num2 == 0) {
                printf("Error: Division by zero\n");
            } else {
                result = num1 / num2;
                printf("Result: %lf\n", result);
            }
            break;
        case 5:
            printf("Enter a number:\n");
            scanf("%lf", &num1);
            if(num1 >= 0) {
                result = sqrt(num1);
                printf("Result: %lf\n", result);
            } else {
                printf("Error: Negative number\n");
            }
            break;
        case 6:
            printf("Enter a number and an exponent:\n");
            scanf("%lf %d", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;
        case 7:
            printf("Enter a number:\n");
            scanf("%lf", &num1);
            if(num1 > 0) {
                result = log(num1);
                printf("Result: %lf\n", result);
            } else {
                printf("Error: Non-positive number\n");
            }
            break;
        case 8:
            printf("Enter an angle in degrees:\n");
            scanf("%lf", &num1);
            result = sin(num1 * PI / 180);
            printf("Result: %lf\n", result);
            break;
        case 9:
            printf("Enter a number:\n");
            scanf("%lf", &num1);
            result = exp(num1);
            printf("Result: %lf\n", result);
            break;
        case 10:
            printf("Generating random number...\n");
            result = rand() % 100;
            printf("Result: %d\n", result);
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}