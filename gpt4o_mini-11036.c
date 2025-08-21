//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#define MAX_HISTORY 100
#define OP_ADD       '+'
#define OP_SUB       '-'
#define OP_MUL       '*'
#define OP_DIV       '/'
#define OP_EXP       '^'
#define OP_SIN       's'
#define OP_COS       'c'
#define OP_TAN       't'
#define OP_LOG       'l'
#define OP_QUIT      'q'

typedef struct {
    char operation;
    double operand1;
    double operand2;
    double result;
} HistoryEntry;

HistoryEntry history[MAX_HISTORY];
int history_count = 0;

void add_history(char operation, double op1, double op2, double result) {
    if (history_count < MAX_HISTORY) {
        history[history_count].operation = operation;
        history[history_count].operand1 = op1;
        history[history_count].operand2 = op2;
        history[history_count].result = result;
        history_count++;
    } else {
        for (int i = 1; i < MAX_HISTORY; i++) {
            history[i - 1] = history[i];
        }
        history[MAX_HISTORY - 1].operation = operation;
        history[MAX_HISTORY - 1].operand1 = op1;
        history[MAX_HISTORY - 1].operand2 = op2;
        history[MAX_HISTORY - 1].result = result;
    }
}

void print_history() {
    printf("\nCalculation History:\n");
    for (int i = 0; i < history_count; i++) {
        printf("%d: %.2lf %c %.2lf = %.2lf\n", i + 1, history[i].operand1, history[i].operation, history[i].operand2, history[i].result);
    }
    printf("\n");
}

double calculate(double op1, double op2, char operation) {
    switch (operation) {
        case OP_ADD: return op1 + op2;
        case OP_SUB: return op1 - op2;
        case OP_MUL: return op1 * op2;
        case OP_DIV: 
            if (op2 != 0) {
                return op1 / op2;
            } else {
                printf("Error: Division by zero!\n");
                return NAN;
            }
        case OP_EXP: return pow(op1, op2);
        case OP_SIN: return sin(op1);
        case OP_COS: return cos(op1);
        case OP_TAN: return tan(op1);
        case OP_LOG: return log(op1);
        default: 
            printf("Error: Unknown operation '%c'\n", operation);
            return NAN;
    }
}

void start_calculator() {
    char operation;
    double op1, op2, result;

    printf("Welcome to the Scientific Calculator!\n");
    printf("Operations: +, -, *, /, ^ (exponential), s (sin), c (cos), t (tan), l (log), q (quit)\n");

    while (1) {
        printf("Enter operation: ");
        scanf(" %c", &operation);
        
        if (operation == OP_QUIT) {
            printf("Exiting Calculator. Goodbye!\n");
            break;
        }

        if (operation == OP_SIN || operation == OP_COS || operation == OP_TAN || operation == OP_LOG) {
            printf("Enter operand: ");
            scanf("%lf", &op1);
            result = calculate(op1, 0, operation);
            if (!isnan(result)) {
                printf("Result: %.2lf\n", result);
                add_history(operation, op1, 0, result);
            }
        } else {
            printf("Enter first operand: ");
            scanf("%lf", &op1);
            printf("Enter second operand: ");
            scanf("%lf", &op2);
            result = calculate(op1, op2, operation);
            if (!isnan(result)) {
                printf("Result: %.2lf\n", result);
                add_history(operation, op1, op2, result);
            }
        }
        print_history();
    }
}

int main() {
    start_calculator();
    return 0;
}