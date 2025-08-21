//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double calculate(char *expr) {
    double stack[100];
    int top = -1;
    char *p = expr;
    while (*p != '\0') {
        if (*p >= '0' && *p <= '9') {
            double num = 0;
            while (*p >= '0' && *p <= '9') {
                num = num * 10 + (*p - '0');
                p++;
            }
            stack[++top] = num;
        } else {
            double op2 = stack[top--];
            double op1 = stack[top--];
            switch (*p) {
                case '+':
                    stack[++top] = op1 + op2;
                    break;
                case '-':
                    stack[++top] = op1 - op2;
                    break;
                case '*':
                    stack[++top] = op1 * op2;
                    break;
                case '/':
                    stack[++top] = op1 / op2;
                    break;
                case '^':
                    stack[++top] = pow(op1, op2);
                    break;
                case 's':
                    stack[++top] = sin(op1);
                    break;
                case 'c':
                    stack[++top] = cos(op1);
                    break;
                case 't':
                    stack[++top] = tan(op1);
                    break;
                case 'l':
                    stack[++top] = log(op1);
                    break;
            }
            p++;
        }
    }
    return stack[top];
}

int main() {
    char expr[100];
    printf("Enter the expression: ");
    scanf("%s", expr);
    printf("Result: %f\n", calculate(expr));
    return 0;
}