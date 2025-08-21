//Falcon-180B DATASET v1.0 Category: Database querying ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VARIABLES 100
#define MAX_VARIABLE_LENGTH 50

typedef struct {
    char name[MAX_VARIABLE_LENGTH];
    int value;
} Variable;

Variable variables[MAX_VARIABLES];
int num_variables = 0;

void add_variable(char* name, int value) {
    if (num_variables >= MAX_VARIABLES) {
        printf("Error: Too many variables.\n");
        exit(1);
    }
    strcpy(variables[num_variables].name, name);
    variables[num_variables].value = value;
    num_variables++;
}

void print_variables() {
    printf("Variables:\n");
    for (int i = 0; i < num_variables; i++) {
        printf("%s = %d\n", variables[i].name, variables[i].value);
    }
}

void execute_query(char* query) {
    char* token = strtok(query, " ");
    while (token!= NULL) {
        if (strcmp(token, "SELECT") == 0) {
            char* variable_name = strtok(NULL, " ");
            int variable_index = -1;
            for (int i = 0; i < num_variables; i++) {
                if (strcmp(variables[i].name, variable_name) == 0) {
                    variable_index = i;
                    break;
                }
            }
            if (variable_index == -1) {
                printf("Error: Variable not found.\n");
            } else {
                printf("%s = %d\n", variables[variable_index].name, variables[variable_index].value);
            }
        } else if (strcmp(token, "UPDATE") == 0) {
            char* variable_name = strtok(NULL, " ");
            int variable_index = -1;
            for (int i = 0; i < num_variables; i++) {
                if (strcmp(variables[i].name, variable_name) == 0) {
                    variable_index = i;
                    break;
                }
            }
            if (variable_index == -1) {
                printf("Error: Variable not found.\n");
            } else {
                int new_value = atoi(strtok(NULL, " "));
                variables[variable_index].value = new_value;
            }
        } else {
            printf("Error: Invalid query.\n");
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    add_variable("x", 5);
    add_variable("y", 10);
    add_variable("z", 15);
    print_variables();
    execute_query("SELECT x");
    execute_query("UPDATE y 20");
    print_variables();
    return 0;
}