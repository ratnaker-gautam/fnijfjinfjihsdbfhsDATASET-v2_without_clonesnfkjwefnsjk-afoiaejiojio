//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_INPUT_SIZE 100
#define MAX_OPERATORS 10

int input_index = 0;
char input[MAX_INPUT_SIZE];
char *operators[MAX_OPERATORS];
int num_operators = 0;

void add_operator(char *op) {
    if (num_operators >= MAX_OPERATORS) {
        printf("Error: Too many operators.\n");
        return;
    }
    operators[num_operators++] = op;
}

int is_operator(char *op) {
    for (int i = 0; i < num_operators; i++) {
        if (strcmp(op, operators[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

double evaluate_expression(char *expr) {
    double result = 0;
    char *token = strtok(expr, " ");
    while (token!= NULL) {
        if (isdigit(token[0])) {
            result += atof(token);
        } else if (is_operator(token)) {
            double num2 = atof(strtok(NULL, " "));
            result = (isdigit(token[0])? result : num2) + (isdigit(token[0])? num2 : result);
        }
        token = strtok(NULL, " ");
    }
    return result;
}

int main() {
    printf("Enter an expression in infix notation (e.g. 5 + 3 * 2):\n");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0';

    char *token = strtok(input, " ");
    while (token!= NULL) {
        if (isdigit(token[0])) {
            printf("%s ", token);
        } else if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0 || strcmp(token, "/") == 0) {
            add_operator(token);
        }
        token = strtok(NULL, " ");
    }

    double result = evaluate_expression(input);
    printf("Result: %lf\n", result);

    return 0;
}