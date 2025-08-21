//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VARIABLES 10

#define VARIABLE_NAME_LENGTH 20

typedef struct {
    char name[VARIABLE_NAME_LENGTH];
    double value;
} Variable;

Variable variables[MAX_VARIABLES];
int num_variables;

void add_variable(char* name) {
    if (num_variables >= MAX_VARIABLES) {
        printf("Error: Too many variables.\n");
        exit(1);
    }

    strcpy(variables[num_variables].name, name);
    variables[num_variables].value = 0;
    num_variables++;
}

void set_variable_value(char* name, double value) {
    int i;

    for (i = 0; i < num_variables; i++) {
        if (strcmp(variables[i].name, name) == 0) {
            variables[i].value = value;
            return;
        }
    }

    printf("Error: Variable '%s' not found.\n", name);
    exit(1);
}

double get_variable_value(char* name) {
    int i;

    for (i = 0; i < num_variables; i++) {
        if (strcmp(variables[i].name, name) == 0) {
            return variables[i].value;
        }
    }

    printf("Error: Variable '%s' not found.\n", name);
    exit(1);
}

void print_variables() {
    int i;

    for (i = 0; i < num_variables; i++) {
        printf("%s = %f\n", variables[i].name, variables[i].value);
    }
}

int main() {
    add_variable("x");
    add_variable("y");
    add_variable("z");

    set_variable_value("x", 1);
    set_variable_value("y", 2);
    set_variable_value("z", 3);

    print_variables();

    return 0;
}