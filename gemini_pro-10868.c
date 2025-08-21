//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef enum {
    OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_POW, OP_MOD, OP_SIN, OP_COS, OP_TAN, OP_LN, OP_LOG, OP_SQRT, OP_QUIT
} operation_t;

double perform_operation(operation_t op, double a, double b) {
    switch (op) {
        case OP_ADD: return a + b;
        case OP_SUB: return a - b;
        case OP_MUL: return a * b;
        case OP_DIV: return a / b;
        case OP_POW: return pow(a, b);
        case OP_MOD: return (int)a % (int)b;
        case OP_SIN: return sin(a);
        case OP_COS: return cos(a);
        case OP_TAN: return tan(a);
        case OP_LN: return log(a);
        case OP_LOG: return log10(a);
        case OP_SQRT: return sqrt(a);
        default: return NAN;
    }
}

int main() {
    char input[100];
    double a, b;
    operation_t op;

    printf("Welcome to the Scientific Calculator!\n");

    while (1) {
        printf("Enter the first number: ");
        scanf("%lf", &a);

        printf("Enter the operation (+, -, *, /, ^, %, sin, cos, tan, ln, log, sqrt, q to quit): ");
        scanf("%s", input);

        switch (input[0]) {
            case '+': op = OP_ADD; break;
            case '-': op = OP_SUB; break;
            case '*': op = OP_MUL; break;
            case '/': op = OP_DIV; break;
            case '^': op = OP_POW; break;
            case '%': op = OP_MOD; break;
            case 's': op = OP_SIN; break;
            case 'c': op = OP_COS; break;
            case 't': op = OP_TAN; break;
            case 'l': op = OP_LN; break;
            case 'g': op = OP_LOG; break;
            case 'r': op = OP_SQRT; break;
            case 'q': op = OP_QUIT; break;
            default: printf("Invalid operation!\n"); continue;
        }

        if (op == OP_QUIT) {
            printf("Goodbye!\n");
            return 0;
        }

        printf("Enter the second number: ");
        scanf("%lf", &b);

        printf("The result is: %lf\n", perform_operation(op, a, b));
    }

    return 0;
}