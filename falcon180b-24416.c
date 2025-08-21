//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multivariable
#include <stdio.h>

#define PI 3.14159265358979323846
#define E 2.71828182845904523536

int main() {
    double num1, num2, result;
    char operator;

    printf("Enter first number: ");
    scanf("%lf", &num1);

    printf("Enter second number: ");
    scanf("%lf", &num2);

    printf("Enter operator (+, -, *, /, sin, cos, tan, log, ln, sqrt): ");
    scanf("%c", &operator);

    switch(operator) {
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
            if(num2 == 0) {
                printf("Error: Division by zero.\n");
                return 0;
            }
            result = num1 / num2;
            break;
        case's':
            result = sin(num1) * sin(num2) + cos(num1) * cos(num2);
            break;
        case 'c':
            result = cos(num1) * cos(num2) - sin(num1) * sin(num2);
            break;
        case 't':
            result = tan(num1) + tan(num2);
            break;
        case 'l':
            result = log10(num2) / log10(num1);
            break;
        case 'n':
            result = log(num2) / log(num1);
            break;
        case 'q':
            result = sqrt(num1 * num1 + num2 * num2);
            break;
        default:
            printf("Error: Invalid operator.\n");
            return 0;
    }

    printf("Result: %lf\n", result);

    return 0;
}