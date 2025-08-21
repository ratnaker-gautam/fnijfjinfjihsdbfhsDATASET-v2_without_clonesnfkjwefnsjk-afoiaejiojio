//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double num1, num2, result;
    char operation;

    printf("Enter the first number: ");
    scanf("%lf", &num1);

    printf("Enter the second number: ");
    scanf("%c", &operation);

    printf("Enter the operation (+, -, *, /): ");
    scanf("%c", &operation);

    switch(operation) {
        case '+':
            result = num1 + num2;
            printf("Result: %lf\n", result);
            break;
        case '-':
            result = num1 - num2;
            printf("Result: %lf\n", result);
            break;
        case '*':
            result = num1 * num2;
            printf("Result: %lf\n", result);
            break;
        case '/':
            if(num2 == 0) {
                printf("Error: Division by zero\n");
            } else {
                result = num1 / num2;
                printf("Result: %lf\n", result);
            }
            break;
        case '^':
            result = pow(num1, num2);
            printf("Result: %lf\n", result);
            break;
        case's':
            result = sin(num1);
            printf("Result: %lf\n", result);
            break;
        case 'c':
            result = cos(num1);
            printf("Result: %lf\n", result);
            break;
        case 't':
            result = tan(num1);
            printf("Result: %lf\n", result);
            break;
        case 'l':
            result = log(num1);
            printf("Result: %lf\n", result);
            break;
        case 'n':
            result = sqrt(num1);
            printf("Result: %lf\n", result);
            break;
        default:
            printf("Invalid operation\n");
    }

    return 0;
}