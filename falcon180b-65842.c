//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    char operation[100];
    int a, b;
    double result;
    printf("Enter an operation in the format 'a operator b' where a and b are integers or doubles:\n");
    scanf("%s", operation);
    sscanf(operation, "%d %c %d", &a, &operation[0], &b);
    switch(operation[0]) {
        case '+':
            result = a + b;
            printf("%.2f + %.2f = %.2f\n", a, b, result);
            break;
        case '-':
            result = a - b;
            printf("%.2f - %.2f = %.2f\n", a, b, result);
            break;
        case '*':
            result = a * b;
            printf("%.2f * %.2f = %.2f\n", a, b, result);
            break;
        case '/':
            if(b == 0) {
                printf("Error: Division by zero\n");
            } else {
                result = a / b;
                printf("%.2f / %.2f = %.2f\n", a, b, result);
            }
            break;
        case '^':
            result = pow(a, b);
            printf("%.2f ^ %.2f = %.2f\n", a, b, result);
            break;
        case's':
            result = sin(a);
            printf("sin(%.2f) = %.2f\n", a, result);
            break;
        case 'c':
            result = cos(a);
            printf("cos(%.2f) = %.2f\n", a, result);
            break;
        case 't':
            result = tan(a);
            printf("tan(%.2f) = %.2f\n", a, result);
            break;
        case 'l':
            result = log(a);
            printf("log(%.2f) = %.2f\n", a, result);
            break;
        case 'n':
            result = sqrt(a);
            printf("sqrt(%.2f) = %.2f\n", a, result);
            break;
        default:
            printf("Invalid operation\n");
            break;
    }
    return 0;
}