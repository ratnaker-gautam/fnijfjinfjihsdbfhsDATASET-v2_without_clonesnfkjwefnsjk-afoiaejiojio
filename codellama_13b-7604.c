//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    char operation;
    double num1, num2, result;

    printf("Welcome to the C Scientific Calculator!\n");
    printf("Enter an operation (e.g. +, -, *, /, ^, sin, cos, tan, sqrt): ");
    scanf("%c", &operation);

    printf("Enter the first number: ");
    scanf("%lf", &num1);

    printf("Enter the second number: ");
    scanf("%lf", &num2);

    switch (operation) {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            result = num1 / num2;
            break;
        case '^':
            result = pow(num1, num2);
            break;
        case 'sin':
            result = sin(num1);
            break;
        case 'cos':
            result = cos(num1);
            break;
        case 'tan':
            result = tan(num1);
            break;
        case 'sqrt':
            result = sqrt(num1);
            break;
        default:
            printf("Invalid operation.\n");
            return 1;
    }

    printf("The result is: %f\n", result);

    return 0;
}