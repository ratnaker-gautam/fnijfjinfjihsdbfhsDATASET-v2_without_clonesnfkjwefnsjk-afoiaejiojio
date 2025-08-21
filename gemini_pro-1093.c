//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double num1;
    double num2;
    char op;
} Expression;

Expression* parseExpression(const char* expr) {
    Expression* e = malloc(sizeof(Expression));
    sscanf(expr, "%lf %c %lf", &e->num1, &e->op, &e->num2);
    return e;
}

double calculate(Expression* e) {
    switch (e->op) {
        case '+':
            return e->num1 + e->num2;
        case '-':
            return e->num1 - e->num2;
        case '*':
            return e->num1 * e->num2;
        case '/':
            return e->num1 / e->num2;
        case '^':
            return pow(e->num1, e->num2);
        default:
            fprintf(stderr, "Invalid operator: %c\n", e->op);
            return NAN;
    }
}

void printResult(double result) {
    printf("The result is: %.2f\n", result);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <expression>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Expression* e = parseExpression(argv[1]);
    double result = calculate(e);
    printResult(result);

    free(e);

    return EXIT_SUCCESS;
}