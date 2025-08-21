//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: scientific
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_TOKENS 50

typedef struct {
    char *name;
    double value;
} Variable;

Variable variables[MAX_TOKENS];
int num_variables;

int get_variable_index(char *name) {
    for (int i = 0; i < num_variables; i++) {
        if (strcmp(variables[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_variable(char *name, double value) {
    if (num_variables >= MAX_TOKENS) {
        printf("Error: Too many variables.\n");
        exit(1);
    }
    variables[num_variables].name = strdup(name);
    variables[num_variables].value = value;
    num_variables++;
}

int main() {
    char line[MAX_LINE_SIZE];
    char *tokens[MAX_TOKENS];
    int num_tokens;

    num_variables = 0;

    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL) {
        num_tokens = tokenize(line, tokens);

        if (num_tokens == 0) {
            continue;
        }

        if (strcmp(tokens[0], "set") == 0) {
            if (num_tokens!= 3) {
                printf("Error: Invalid set statement.\n");
                exit(1);
            }
            add_variable(tokens[1], atof(tokens[2]));
        } else if (strcmp(tokens[0], "calculate") == 0) {
            if (num_tokens!= 2) {
                printf("Error: Invalid calculate statement.\n");
                exit(1);
            }
            int index = get_variable_index(tokens[1]);
            if (index == -1) {
                printf("Error: Undefined variable.\n");
                exit(1);
            }
            printf("%.2f\n", variables[index].value);
        }
    }

    return 0;
}

int tokenize(char *line, char **tokens) {
    char *token;
    int num_tokens = 0;

    token = strtok(line, " ");
    while (token!= NULL) {
        tokens[num_tokens] = token;
        num_tokens++;
        token = strtok(NULL, " ");
    }

    return num_tokens;
}