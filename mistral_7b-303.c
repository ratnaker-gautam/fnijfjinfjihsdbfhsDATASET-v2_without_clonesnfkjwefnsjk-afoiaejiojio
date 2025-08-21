//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef enum { ADD, SUB, MUL, DIV, MOD, POW } Arithmetic_Operation;

typedef struct {
    int num1;
    int num2;
    Arithmetic_Operation op;
} Arithmetic_Expression;

Arithmetic_Expression generate_random_expression() {
    Arithmetic_Expression expr;
    int random_num;
    Arithmetic_Operation random_op;

    expr.num1 = rand() % 100;
    expr.num2 = rand() % 100;

    random_op = (Arithmetic_Operation)(rand() % 6);

    switch (random_op) {
        case ADD:
            expr.op = ADD;
            break;
        case SUB:
            expr.op = SUB;
            break;
        case MUL:
            expr.op = MUL;
            break;
        case DIV:
            expr.op = DIV;
            break;
        case MOD:
            expr.op = MOD;
            break;
        case POW:
            expr.op = POW;
            expr.num2 = rand() % expr.num1 + 1;
            break;
    }

    return expr;
}

void print_expression(Arithmetic_Expression expr) {
    switch (expr.op) {
        case ADD:
            printf("Addition: %d + %d = ", expr.num1, expr.num2);
            break;
        case SUB:
            printf("Subtraction: %d - %d = ", expr.num1, expr.num2);
            break;
        case MUL:
            printf("Multiplication: %d * %d = ", expr.num1, expr.num2);
            break;
        case DIV:
            printf("Division: %d / %d = ", expr.num1, expr.num2);
            break;
        case MOD:
            printf("Modulus: %d %% %d = ", expr.num1, expr.num2);
            break;
        case POW:
            printf("Exponentiation: %d ^ %d = ", expr.num1, expr.num2);
            break;
    }

    printf("%d\n", (expr.op == MOD) ? expr.num1 % expr.num2 : pow(expr.num1, expr.num2));
}

int main() {
    srand(time(NULL));
    int i;

    printf("Shape-shifting Arithmetic Program:\n");

    for (i = 0; i < 10; i++) {
        Arithmetic_Expression expr = generate_random_expression();
        print_expression(expr);
    }

    return 0;
}