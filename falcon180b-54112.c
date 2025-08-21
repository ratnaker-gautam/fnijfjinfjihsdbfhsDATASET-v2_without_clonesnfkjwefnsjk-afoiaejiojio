//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to evaluate an expression
double evaluate_expression(char* expression) {
    double result = 0;
    int i = 0;
    char* token = strtok(expression, " ");
    while (token!= NULL) {
        if (strcmp(token, "+") == 0) {
            result += evaluate_expression(strtok(NULL, " "));
        } else if (strcmp(token, "-") == 0) {
            result -= evaluate_expression(strtok(NULL, " "));
        } else if (strcmp(token, "*") == 0) {
            result *= evaluate_expression(strtok(NULL, " "));
        } else if (strcmp(token, "/") == 0) {
            result /= evaluate_expression(strtok(NULL, " "));
        } else if (strcmp(token, "sin") == 0) {
            result = sin(evaluate_expression(strtok(NULL, " ")));
        } else if (strcmp(token, "cos") == 0) {
            result = cos(evaluate_expression(strtok(NULL, " ")));
        } else if (strcmp(token, "tan") == 0) {
            result = tan(evaluate_expression(strtok(NULL, " ")));
        } else if (strcmp(token, "log") == 0) {
            result = log(evaluate_expression(strtok(NULL, " ")));
        } else if (strcmp(token, "exp") == 0) {
            result = exp(evaluate_expression(strtok(NULL, " ")));
        } else {
            result = atof(token);
        }
        i++;
        if (i >= MAX_LENGTH) {
            printf("Error: Expression too long.\n");
            exit(1);
        }
        token = strtok(NULL, " ");
    }
    return result;
}

int main() {
    char expression[MAX_LENGTH];
    printf("Enter an expression: ");
    fgets(expression, MAX_LENGTH, stdin);
    double result = evaluate_expression(expression);
    printf("Result: %f\n", result);
    return 0;
}