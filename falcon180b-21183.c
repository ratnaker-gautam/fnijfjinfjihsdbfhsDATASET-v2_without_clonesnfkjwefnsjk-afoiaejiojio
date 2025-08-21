//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_EXPR_LEN 100
#define MAX_VAR_NUM 26

typedef struct {
    char *name;
    double value;
} Variable;

Variable vars[MAX_VAR_NUM] = {{.name = "x",.value = 0}, {.name = "y",.value = 0}, {.name = "z",.value = 0}};

char expr[MAX_EXPR_LEN];
int expr_len;

void push_expr(char c) {
    if (expr_len >= MAX_EXPR_LEN - 1) {
        printf("Error: Expression too long\n");
        exit(1);
    }
    expr[expr_len] = c;
    expr_len++;
    expr[expr_len] = '\0';
}

void pop_expr() {
    expr_len--;
    expr[expr_len] = '\0';
}

int is_operator(char c) {
    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '^':
            return 1;
        default:
            return 0;
    }
}

int is_number(char c) {
    return isdigit(c) || c == '.' || c == '-';
}

int is_variable(char c) {
    return isalpha(c);
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return -1;
    }
}

void evaluate_expr() {
    int i;
    for (i = 0; i < expr_len; i++) {
        if (is_number(expr[i])) {
            push_expr(' ');
        } else if (is_operator(expr[i])) {
            while (precedence(expr[i]) <= precedence(expr[expr_len - 1])) {
                evaluate_expr();
            }
            push_expr(expr[i]);
        } else if (is_variable(expr[i])) {
            int j;
            for (j = 0; j < MAX_VAR_NUM; j++) {
                if (strcmp(expr[i], vars[j].name) == 0) {
                    push_expr(' ');
                    break;
                }
            }
            if (j == MAX_VAR_NUM) {
                printf("Error: Undefined variable '%c'\n", expr[i]);
                exit(1);
            }
        } else {
            printf("Error: Invalid character '%c'\n", expr[i]);
            exit(1);
        }
    }
    evaluate_expr();
}

int main() {
    char input[MAX_EXPR_LEN];
    int i;
    for (i = 0; i < MAX_VAR_NUM; i++) {
        vars[i].value = 0;
    }
    printf("Enter an expression: ");
    fgets(input, MAX_EXPR_LEN, stdin);
    expr_len = strlen(input);
    strcpy(expr, input);
    evaluate_expr();
    printf("Result: %lf\n", expr[0] - '0');
    return 0;
}