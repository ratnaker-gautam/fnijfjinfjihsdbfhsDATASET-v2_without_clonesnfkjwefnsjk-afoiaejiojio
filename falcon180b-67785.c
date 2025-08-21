//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LENGTH 100

typedef struct {
    char expression[MAX_LENGTH];
    int length;
} Expression;

Expression create_expression(void) {
    Expression expr = {0};
    return expr;
}

void append_character(Expression *expr, char c) {
    if (expr->length >= MAX_LENGTH) {
        printf("Error: expression too long\n");
        exit(1);
    }
    expr->expression[expr->length++] = c;
}

void print_expression(Expression expr) {
    printf("%s\n", expr.expression);
}

int evaluate_expression(Expression expr) {
    char *endptr;
    double result = strtod(expr.expression, &endptr);
    if (endptr!= expr.expression + expr.length) {
        printf("Error: invalid expression\n");
        exit(1);
    }
    return result;
}

int main(void) {
    Expression expr = create_expression();
    char c;

    // Read input character by character
    while ((c = getchar())!= EOF) {
        if (c == '\n') {
            double result = evaluate_expression(expr);
            printf("%.10f\n", result);
            expr = create_expression();
        } else if (c >= '0' && c <= '9') {
            append_character(&expr, c);
        } else if (c == '.') {
            append_character(&expr, c);
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            append_character(&expr, c);
        } else {
            printf("Error: invalid character '%c'\n", c);
            exit(1);
        }
    }

    return 0;
}