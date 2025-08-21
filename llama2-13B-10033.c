//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NUMBER 100000
#define MAX_OPERATIONS 10

// Structure to represent an expression
typedef struct {
    char operator[2];  // operator (e.g. +, -, *, /)
    int num1, num2;    // numbers being operated
} expression;

// Function to evaluate an expression
int evaluate(expression *exp) {
    int result = 0;

    // Handle basic operations
    if (strcmp(exp->operator, "+") == 0) {
        result = exp->num1 + exp->num2;
    } else if (strcmp(exp->operator, "-") == 0) {
        result = exp->num1 - exp->num2;
    } else if (strcmp(exp->operator, "*") == 0) {
        result = exp->num1 * exp->num2;
    } else if (strcmp(exp->operator, "/") == 0) {
        result = exp->num1 / exp->num2;
    } else {
        // Unsupported operation
        printf("Unsupported operation: %c\n", exp->operator[0]);
        return 0;
    }

    // Handle parentheses
    if (exp->operator[0] == '(') {
        expression *temp = evaluate(exp->num1);
        result = evaluate(temp);
        free(temp);
    }

    return result;
}

// Function to parse an expression
expression *parse(char *str) {
    expression *exp = (expression *)malloc(sizeof(expression));
    char *token = strtok(str, " ");

    // Parse operator and numbers
    exp->operator[0] = token[0];
    exp->num1 = atoi(token + 1);
    token = strtok(NULL, " ");
    exp->num2 = atoi(token + 1);

    return exp;
}

int main() {
    char str[100];
    expression *exp;

    // Example expressions
    strcpy(str, "+ 3 * 4 + 2");
    exp = parse(str);
    printf("Result: %d\n", evaluate(exp));

    strcpy(str, "4 / 2 - 1");
    exp = parse(str);
    printf("Result: %d\n", evaluate(exp));

    strcpy(str, "3 * (4 + 2)");
    exp = parse(str);
    printf("Result: %d\n", evaluate(exp));

    return 0;
}