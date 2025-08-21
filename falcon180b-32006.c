//Falcon-180B DATASET v1.0 Category: Error handling ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define MAX_VARIABLES 100
#define MAX_VARIABLE_LENGTH 100

typedef struct {
    char name[MAX_VARIABLE_LENGTH];
    double value;
} Variable;

Variable variables[MAX_VARIABLES];
int num_variables = 0;

void add_variable(char* name) {
    if (num_variables >= MAX_VARIABLES) {
        printf("Error: Maximum number of variables reached.\n");
        exit(1);
    }
    strcpy(variables[num_variables].name, name);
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

int main() {
    add_variable("x");
    add_variable("y");
    set_variable_value("x", 5.0);
    set_variable_value("y", 10.0);
    printf("The value of x is %f\n", get_variable_value("x"));
    printf("The value of y is %f\n", get_variable_value("y"));
    return 0;
}