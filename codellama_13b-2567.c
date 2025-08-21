//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: energetic
// Scientific Calculator Implementation in C

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT_LENGTH 100

// Function to calculate the value of a given expression
float calculate_expression(char* expression) {
    char* operator = strchr(expression, ' ');
    if (operator == NULL) {
        return atof(expression);
    }

    char* left_operand = malloc(operator - expression + 1);
    strncpy(left_operand, expression, operator - expression);
    left_operand[operator - expression] = '\0';

    char* right_operand = malloc(strlen(expression) - strlen(left_operand) - 1);
    strcpy(right_operand, operator + 1);

    float left = calculate_expression(left_operand);
    float right = calculate_expression(right_operand);

    switch (*operator) {
        case '+':
            return left + right;
        case '-':
            return left - right;
        case '*':
            return left * right;
        case '/':
            return left / right;
        case '^':
            return pow(left, right);
        default:
            printf("Invalid operator '%c'\n", *operator);
            exit(1);
    }
}

int main() {
    char expression[MAX_INPUT_LENGTH];
    printf("Enter an expression: ");
    fgets(expression, MAX_INPUT_LENGTH, stdin);

    float result = calculate_expression(expression);
    printf("Result: %f\n", result);

    return 0;
}