//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_OPERATORS 5
#define MAX_OPERANDS 5
#define MAX_FUNCTIONS 5

typedef struct {
    char name[20];
    int (*func)(double, double);
} Function;

typedef struct {
    char name[20];
    int (*func)(double);
} UnaryFunction;

typedef struct {
    char op[5];
    int precedence;
    int (*func)(double, double);
} Operator;

typedef struct {
    double value;
    int type;
} Operand;

int main() {
    double num1, num2;
    char op[10];
    int choice;

    printf("Enter first number: ");
    scanf("%lf", &num1);

    printf("Enter second number: ");
    scanf("%s", op);

    printf("Enter an operator (+, -, *, /, sin, cos, tan, log, exp, sqrt): ");
    scanf("%s", op);

    switch (op[0]) {
        case '+':
            num2 = 0;
            break;
        case '-':
            num2 = 0 - num1;
            break;
        case '*':
            num2 = num1 * 1;
            break;
        case '/':
            num2 = num1 / 1;
            break;
        case's':
            num2 = sin(num1);
            break;
        case 'c':
            num2 = cos(num1);
            break;
        case 't':
            num2 = tan(num1);
            break;
        case 'l':
            num2 = log(num1);
            break;
        case 'e':
            num2 = exp(num1);
            break;
        case 'q':
            num2 = sqrt(num1);
            break;
        default:
            printf("Invalid operator.\n");
            return 0;
    }

    printf("Result: %lf\n", num2);

    return 0;
}