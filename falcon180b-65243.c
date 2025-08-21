//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 64

typedef struct {
    char *name;
    int value;
} Variable;

Variable *find_variable(Variable *variables, int num_variables, const char *name) {
    for (int i = 0; i < num_variables; i++) {
        if (strcmp(variables[i].name, name) == 0) {
            return &variables[i];
        }
    }
    return NULL;
}

int evaluate_expression(Variable *variables, int num_variables, const char *expression) {
    char *token;
    int result = 0;
    char buffer[MAX_TOKEN_LENGTH];

    while ((token = strtok(expression, " "))!= NULL) {
        if (strcmp(token, "+") == 0) {
            result += evaluate_expression(variables, num_variables, strtok(NULL, " "));
        } else if (strcmp(token, "-") == 0) {
            result -= evaluate_expression(variables, num_variables, strtok(NULL, " "));
        } else if (strcmp(token, "*") == 0) {
            result *= evaluate_expression(variables, num_variables, strtok(NULL, " "));
        } else if (strcmp(token, "/") == 0) {
            result /= evaluate_expression(variables, num_variables, strtok(NULL, " "));
        } else if (isdigit(token[0])) {
            result = atoi(token);
        } else {
            Variable *var = find_variable(variables, num_variables, token);
            if (var == NULL) {
                printf("Error: Undefined variable '%s'\n", token);
                exit(1);
            }
            result = var->value;
        }
    }

    return result;
}

int main() {
    Variable variables[] = {{"x", 10}, {"y", 20}, {"z", 30}};
    int num_variables = sizeof(variables) / sizeof(variables[0]);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *expression = strtok(line, " ");
        int result = evaluate_expression(variables, num_variables, expression);
        printf("%d\n", result);
    }

    return 0;
}