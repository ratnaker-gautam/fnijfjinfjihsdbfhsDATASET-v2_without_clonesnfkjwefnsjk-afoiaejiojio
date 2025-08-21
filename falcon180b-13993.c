//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define E 2.71828182845904523536

int main() {
    char op;
    float num1, num2, result;
    int choice;

    printf("Welcome to the Scientific Calculator!\n");
    printf("Enter your choice:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square root\n");
    printf("6. Power\n");
    printf("7. Exponential\n");
    printf("8. Logarithm\n");
    printf("9. Trigonometric functions\n");
    printf("10. Exit\n");

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter two numbers:\n");
            scanf("%f %f", &num1, &num2);
            result = num1 + num2;
            printf("Result: %f\n", result);
            break;
        case 2:
            printf("Enter two numbers:\n");
            scanf("%f %f", &num1, &num2);
            result = num1 - num2;
            printf("Result: %f\n", result);
            break;
        case 3:
            printf("Enter two numbers:\n");
            scanf("%f %f", &num1, &num2);
            result = num1 * num2;
            printf("Result: %f\n", result);
            break;
        case 4:
            printf("Enter two numbers:\n");
            scanf("%f %f", &num1, &num2);
            if(num2 == 0) {
                printf("Error: Division by zero\n");
            } else {
                result = num1 / num2;
                printf("Result: %f\n", result);
            }
            break;
        case 5:
            printf("Enter a number:\n");
            scanf("%f", &num1);
            result = sqrt(num1);
            printf("Result: %f\n", result);
            break;
        case 6:
            printf("Enter two numbers:\n");
            scanf("%f %f", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %f\n", result);
            break;
        case 7:
            printf("Enter a number:\n");
            scanf("%f", &num1);
            result = exp(num1);
            printf("Result: %f\n", result);
            break;
        case 8:
            printf("Enter two numbers:\n");
            scanf("%f %f", &num1, &num2);
            if(num2 == 0) {
                printf("Error: Logarithm of zero\n");
            } else {
                result = log(num1) / log(num2);
                printf("Result: %f\n", result);
            }
            break;
        case 9:
            printf("Enter an angle in degrees:\n");
            scanf("%f", &num1);
            result = sin(num1 * PI / 180);
            printf("Result: %f\n", result);
            break;
        case 10:
            exit(0);
        default:
            printf("Invalid choice\n");
    }

    return 0;
}