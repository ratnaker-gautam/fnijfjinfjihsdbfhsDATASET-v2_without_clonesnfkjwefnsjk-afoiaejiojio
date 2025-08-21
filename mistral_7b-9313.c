//MISTRAL-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100
#define MAX_VAR 26

typedef struct {
    char name;
    double value;
} Variable;

Variable var[MAX_VAR];
double stack[MAX_SIZE];
int top = -1;

void push(double value) {
    stack[++top] = value;
}

double pop() {
    return stack[top--];
}

void init_variables() {
    for (int i = 0; i < MAX_VAR; i++) {
        var[i].name = 'A' + i;
        var[i].value = 0;
    }
}

void print_stack() {
    for (int i = 0; i <= top; i++) {
        printf("%.2lf ", stack[i]);
    }
    printf("\b\n");
}

double eval_expression(char *expression) {
    int len = strlen(expression);
    double num1, num2, result;
    int i;
    char op;

    for (i = 0; i < MAX_VAR; i++) {
        if (expression[i] == var[i].name) {
            push(var[i].value);
            continue;
        }
    }

    for (i = 0; i < len; i++) {
        op = expression[i];

        num1 = pop();
        num2 = pop();

        switch (op) {
            case '+':
                push(num2 + num1);
                break;
            case '-':
                push(num2 - num1);
                break;
            case '*':
                push(num2 * num1);
                break;
            case '/':
                push(num2 / num1);
                break;
            case '^':
                push(pow(num2, num1));
                break;
            case 's': // sin
                push(sin(num1 * M_PI / 180));
                break;
            case 'c': // cos
                push(cos(num1 * M_PI / 180));
                break;
            case 't': // tan
                push(tan(num1 * M_PI / 180));
                break;
            case 'e': // exp
                push(exp(num1));
                break;
            case 'l': // log
                push(log(num1));
                break;
            case '=': // assign
                var[expression[i + 1] - 'A'].value = num1;
                i++;
                break;
            default:
                printf("Error: Invalid operator %c\n", op);
                exit(1);
        }
    }

    result = pop();
    return result;
}

int main() {
    char expression[MAX_SIZE];
    int i;

    init_variables();

    printf("Enter the expression: ");
    scanf("%s", expression);

    double result = eval_expression(expression);

    printf("Result: %.2lf\n", result);

    return 0;
}