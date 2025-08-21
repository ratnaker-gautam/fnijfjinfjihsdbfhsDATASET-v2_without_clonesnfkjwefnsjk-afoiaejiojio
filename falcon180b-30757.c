//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int choice;
    double num1, num2, result;
    char operation;

    printf("Welcome to the Scientific Calculator!\n");
    printf("Enter your choice:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square root\n");
    printf("6. Power\n");
    printf("7. Factorial\n");
    printf("8. Exit\n");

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
                printf("Error: Division by zero!\n");
            } else {
                result = num1 / num2;
                printf("Result: %lf\n", result);
            }
            break;

        case 5:
            printf("Enter a number:\n");
            scanf("%lf", &num1);
            result = sqrt(num1);
            printf("Result: %lf\n", result);
            break;

        case 6:
            printf("Enter a number:\n");
            scanf("%lf", &num1);
            printf("Enter an exponent:\n");
            scanf("%d", &num2);
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;

        case 7:
            printf("Enter a number:\n");
            scanf("%d", &num1);
            result = tgamma(num1 + 1);
            printf("Result: %lf\n", result);
            break;

        case 8:
            exit(0);

        default:
            printf("Invalid choice!\n");
    }

    return 0;
}