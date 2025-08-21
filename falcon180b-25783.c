//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double x, y, z, result;
    char operator;
    printf("Enter two numbers separated by space:\n");
    scanf("%lf %c %lf", &x, &operator, &y);

    switch(operator) {
        case '+':
            result = x + y;
            printf("%.2lf + %.2lf = %.2lf\n", x, y, result);
            break;
        case '-':
            result = x - y;
            printf("%.2lf - %.2lf = %.2lf\n", x, y, result);
            break;
        case '*':
            result = x * y;
            printf("%.2lf * %.2lf = %.2lf\n", x, y, result);
            break;
        case '/':
            if(y == 0) {
                printf("Cannot divide by zero!\n");
            } else {
                result = x / y;
                printf("%.2lf / %.2lf = %.2lf\n", x, y, result);
            }
            break;
        case '^':
            result = pow(x, y);
            printf("%.2lf ^ %.2lf = %.2lf\n", x, y, result);
            break;
        case's':
            result = sin(x);
            printf("sin(%.2lf) = %.2lf\n", x, result);
            break;
        case 'c':
            result = cos(x);
            printf("cos(%.2lf) = %.2lf\n", x, result);
            break;
        case 't':
            result = tan(x);
            printf("tan(%.2lf) = %.2lf\n", x, result);
            break;
        case 'r':
            result = sqrt(x);
            printf("sqrt(%.2lf) = %.2lf\n", x, result);
            break;
        case 'l':
            result = log(x);
            printf("log(%.2lf) = %.2lf\n", x, result);
            break;
        case 'e':
            result = exp(x);
            printf("exp(%.2lf) = %.2lf\n", x, result);
            break;
        default:
            printf("Invalid operator!\n");
    }
    return 0;
}