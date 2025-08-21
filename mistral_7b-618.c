//MISTRAL-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

typedef struct { double stack[128]; int top; } calculator;

#define MAX_EXPR_LEN 256

void push(calculator *calc, double value) {
    calc->stack[calc->top++] = value;
}

double pop(calculator *calc) {
    if (calc->top <= 0) {
        fprintf(stderr, "Empty stack!\n");
        exit(EXIT_FAILURE);
    }
    return calc->stack[--calc->top];
}

int is_operator(char c) {
    return (strchr("+*-/^", c) != NULL);
}

double calculate_expr(calculator *calc, char *expr) {
    int i = 0;
    double num1, num2, result;

    while (expr[i] != '\0') {
        if (isdigit(expr[i])) {
            num1 = strtod(&expr[i], NULL);
            i += strlen(&expr[i]);
            push(calc, num1);
        } else if (is_operator(expr[i])) {
            num2 = pop(calc);
            num1 = pop(calc);

            switch (expr[i]) {
                case '+':
                    push(calc, num1 + num2);
                    break;
                case '-':
                    push(calc, num1 - num2);
                    break;
                case '*':
                    push(calc, num1 * num2);
                    break;
                case '/':
                    push(calc, num1 / num2);
                    break;
                case '^':
                    push(calc, pow(num1, num2));
                    break;
            }
        } else {
            fprintf(stderr, "Invalid character: %c\n", expr[i]);
            exit(EXIT_FAILURE);
        }

        i++;
    }

    result = pop(calc);
    return result;
}

int main(int argc, char *argv[]) {
    calculator calc;
    double result;
    char expr[MAX_EXPR_LEN];

    calc.top = 0;

    printf("Ephemeral Scientific Calculator\n");
    printf("Enter expression (type 'q' to quit):\n");

    while (fgets(expr, sizeof(expr), stdin) != NULL && strcmp(expr, "q\n") != 0) {
        result = calculate_expr(&calc, expr);
        printf("Result: %.16f\n", result);
        memset(expr, 0, sizeof(expr));
    }

    return EXIT_SUCCESS;
}