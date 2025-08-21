//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_VARS 100

typedef struct {
    char *name;
    double value;
} variable;

variable vars[MAX_VARS];
int num_vars;

void add_variable(char *name) {
    vars[num_vars].name = strdup(name);
    vars[num_vars].value = 0;
    num_vars++;
}

int find_variable(char *name) {
    for (int i = 0; i < num_vars; i++) {
        if (strcmp(vars[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void print_variables() {
    for (int i = 0; i < num_vars; i++) {
        printf("%s = %g\n", vars[i].name, vars[i].value);
    }
}

void execute_command(char *cmd) {
    char *token;
    char *eq_pos;
    int var_index;

    token = strtok(cmd, " ");
    while (token!= NULL) {
        eq_pos = strchr(token, '=');
        if (eq_pos!= NULL) {
            *eq_pos = '\0';
            var_index = find_variable(token);
            if (var_index!= -1) {
                vars[var_index].value = atof(eq_pos + 1);
            } else {
                printf("Variable '%s' not found.\n", token);
            }
        } else {
            printf("Invalid command: %s\n", token);
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    char input[MAX_SIZE];
    char *cmd;

    printf("Welcome to the Cryptic Math Calculator!\n");
    printf("Enter commands in the format: VARIABLE = VALUE\n");
    printf("Supported functions: sin, cos, tan, log, exp, sqrt, pow\n");

    while (fgets(input, MAX_SIZE, stdin)!= NULL) {
        cmd = strtok(input, "\n");
        execute_command(cmd);
        print_variables();
    }

    return 0;
}