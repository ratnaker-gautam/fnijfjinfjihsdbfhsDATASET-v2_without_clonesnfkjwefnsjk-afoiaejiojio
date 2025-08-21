//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double num1, num2, result;
    char operation;

    printf("Enter an operation (+, -, *, /, sin, cos, tan, sqrt, pow): ");
    scanf("%c", &operation);

    switch(operation) {
        case '+':
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 + num2;
            printf("Result: %lf\n", result);
            break;

        case '-':
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 - num2;
            printf("Result: %lf\n", result);
            break;

        case '*':
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = num1 * num2;
            printf("Result: %lf\n", result);
            break;

        case '/':
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            if(num2 == 0) {
                printf("Error: Division by zero\n");
            } else {
                result = num1 / num2;
                printf("Result: %lf\n", result);
            }
            break;

        case's':
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = sin(num1 * PI / 180);
            printf("Result: %lf\n", result);
            break;

        case 'c':
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = cos(num1 * PI / 180);
            printf("Result: %lf\n", result);
            break;

        case 't':
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = tan(num1 * PI / 180);
            printf("Result: %lf\n", result);
            break;

        case 'r':
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = sqrt(num1);
            printf("Result: %lf\n", result);
            break;

        case 'p':
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;

        default:
            printf("Invalid operation\n");
    }

    return 0;
}