//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPERANDS 10
#define MAX_EXPRESSIONS 50

// Global variables
int numOperands = 0;
char *operands[MAX_OPERANDS];
char *expressions[MAX_EXPRESSIONS];

// Function to get input from the user
void getInput() {
    printf("Enter an expression (e.g. 2 + 3 * 4): ");
    scanf("%s", expressions[numOperands]);
    numOperands++;
}

// Function to evaluate the expression
int evaluate(char *expression) {
    int res = 0;
    int i = 0;
    char op;

    while ((op = expression[i]) != ' ') {
        if (op == '+') {
            res += atoi(expression + i + 1);
        } else if (op == '-') {
            res -= atoi(expression + i + 1);
        } else if (op == '*') {
            res *= atoi(expression + i + 1);
        } else if (op == '/') {
            res /= atoi(expression + i + 1);
        } else if (op == '%') {
            res %= atoi(expression + i + 1);
        }
        i++;
    }
    return res;
}

int main() {
    srand(time(NULL));

    // Initialize operands and expressions
    for (int i = 0; i < MAX_OPERANDS; i++) {
        operands[i] = malloc(100);
    }
    for (int i = 0; i < MAX_EXPRESSIONS; i++) {
        expressions[i] = malloc(100);
    }

    // Get input from the user until they enter "QUIT"
    while (1) {
        getInput();
        int res = evaluate(expressions[numOperands - 1]);
        printf("Result: %d\n", res);

        // Check if the user entered "QUIT"
        if (strcmp(expressions[numOperands - 1], "QUIT") == 0) {
            break;
        }
    }

    // Free memory
    for (int i = 0; i < MAX_OPERANDS; i++) {
        free(operands[i]);
    }
    for (int i = 0; i < MAX_EXPRESSIONS; i++) {
        free(expressions[i]);
    }

    return 0;
}