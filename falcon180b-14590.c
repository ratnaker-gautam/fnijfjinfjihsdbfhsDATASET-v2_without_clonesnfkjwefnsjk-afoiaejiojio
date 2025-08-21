//Falcon-180B DATASET v1.0 Category: Error handling ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

#define MAX_VARIABLES 100
#define MAX_VARIABLE_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_VARIABLE_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} variable_t;

int num_variables = 0;
variable_t variables[MAX_VARIABLES];

void add_variable(char *name, char *value) {
    if (num_variables >= MAX_VARIABLES) {
        printf("Error: Too many variables.\n");
        exit(1);
    }

    strncpy(variables[num_variables].name, name, MAX_VARIABLE_NAME_LENGTH);
    strncpy(variables[num_variables].value, value, MAX_VALUE_LENGTH);

    num_variables++;
}

int get_variable_index(char *name) {
    int i;

    for (i = 0; i < num_variables; i++) {
        if (strcmp(variables[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    add_variable("x", "5");
    add_variable("y", "10");

    int x_index = get_variable_index("x");
    int y_index = get_variable_index("y");

    if (x_index == -1 || y_index == -1) {
        printf("Error: Variable not found.\n");
        exit(1);
    }

    int x = atoi(variables[x_index].value);
    int y = atoi(variables[y_index].value);

    int result = x + y;

    printf("Result: %d\n", result);

    return 0;
}