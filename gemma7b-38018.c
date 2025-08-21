//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_VAR 10

typedef struct Variable {
    char name[MAX_VAR];
    double value;
} Variable;

Variable variables[MAX_VAR];

void initVariables() {
    for (int i = 0; i < MAX_VAR; i++) {
        variables[i].name[0] = '\0';
        variables[i].value = 0.0;
    }
}

void setVariable(char *name, double value) {
    for (int i = 0; i < MAX_VAR; i++) {
        if (!variables[i].name[0]) {
            variables[i].name[0] = name;
            variables[i].value = value;
            return;
        }
    }

    printf("Error: Variable limit exceeded.\n");
}

double getVariable(char *name) {
    for (int i = 0; i < MAX_VAR; i++) {
        if (strcmp(variables[i].name, name) == 0) {
            return variables[i].value;
        }
    }

    printf("Error: Variable not found.\n");
    return 0.0;
}

int main() {
    initVariables();

    setVariable("a", 10.0);
    setVariable("b", 20.0);
    setVariable("c", 30.0);

    double value = getVariable("a") + getVariable("b") * getVariable("c");

    printf("The result is: %f\n", value);

    return 0;
}