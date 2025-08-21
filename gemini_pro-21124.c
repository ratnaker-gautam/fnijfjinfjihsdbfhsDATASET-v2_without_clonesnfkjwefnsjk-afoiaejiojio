//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    char op;
    double num1, num2;

    printf("Enter an operator (+, -, *, /): ");
    scanf(" %c", &op);

    printf("Enter two numbers: ");
    scanf(" %lf %lf", &num1, &num2);

    switch (op) {
        case '+':
            printf("%.2lf + %.2lf = %.2lf\n", num1, num2, num1 + num2);
            break;
        case '-':
            printf("%.2lf - %.2lf = %.2lf\n", num1, num2, num1 - num2);
            break;
        case '*':
            printf("%.2lf * %.2lf = %.2lf\n", num1, num2, num1 * num2);
            break;
        case '/':
            if (num2 == 0) {
                printf("Error: division by zero\n");
            } else {
                printf("%.2lf / %.2lf = %.2lf\n", num1, num2, num1 / num2);
            }
            break;
        case '^':
            printf("%.2lf ^ %.2lf = %.2lf\n", num1, num2, pow(num1, num2));
            break;
        case 's':
            printf("sin(%.2lf) = %.2lf\n", num1, sin(num1));
            break;
        case 'c':
            printf("cos(%.2lf) = %.2lf\n", num1, cos(num1));
            break;
        case 't':
            printf("tan(%.2lf) = %.2lf\n", num1, tan(num1));
            break;
        case 'l':
            printf("log(%.2lf) = %.2lf\n", num1, log(num1));
            break;
        default:
            printf("Error: invalid operator\n");
    }

    return 0;
}