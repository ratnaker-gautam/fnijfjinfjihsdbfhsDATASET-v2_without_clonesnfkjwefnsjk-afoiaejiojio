//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef enum {
    ADD,
    SUBTRACT,
    MULTIPLY,
    DIVIDE,
    POWER,
    SIN,
    COS,
    TAN,
    LOG,
    LN,
    SQRT,
    CBRT,
    FACTORIAL,
    PERCENTAGE
} Operator;

char *operators[] = {"+", "-", "*", "/", "^", "sin", "cos", "tan", "log", "ln", "sqrt", "cbrt", "!", "%"};

double operate(Operator op, double a, double b) {
    switch (op) {
        case ADD:
            return a + b;
        case SUBTRACT:
            return a - b;
        case MULTIPLY:
            return a * b;
        case DIVIDE:
            return a / b;
        case POWER:
            return pow(a, b);
        case SIN:
            return sin(a);
        case COS:
            return cos(a);
        case TAN:
            return tan(a);
        case LOG:
            return log10(a);
        case LN:
            return log(a);
        case SQRT:
            return sqrt(a);
        case CBRT:
            return cbrt(a);
        case FACTORIAL:
            if (a < 0) {
                printf("Error: Negative factorial is undefined.\n");
                exit(1);
            }
            double factorial = 1;
            for (int i = 1; i <= a; i++) {
                factorial *= i;
            }
            return factorial;
        case PERCENTAGE:
            return a * b / 100;
    }
}

int main() {
    while (1) {
        printf("Enter an expression (e.g. 2 + 3): ");
        char input[1024];
        scanf("%[^\n]%*c", input);

        char *tokens[10];
        int numTokens = 0;
        char *token = strtok(input, " ");
        while (token != NULL) {
            tokens[numTokens++] = token;
            token = strtok(NULL, " ");
        }

        if (numTokens != 3) {
            printf("Error: Invalid expression.\n");
            continue;
        }

        double a = atof(tokens[0]);
        double b = atof(tokens[2]);

        Operator op;
        for (int i = 0; i < 14; i++) {
            if (strcmp(tokens[1], operators[i]) == 0) {
                op = i;
                break;
            }
        }

        double result = operate(op, a, b);
        printf("Result: %f\n", result);
    }

    return 0;
}