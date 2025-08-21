//Falcon-180B DATASET v1.0 Category: Memory management ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VARIABLES 100
#define MAX_VARIABLE_LENGTH 100

typedef struct {
    char name[MAX_VARIABLE_LENGTH];
    int value;
    int size;
} Variable;

Variable variables[MAX_VARIABLES];
int numVariables = 0;

void addVariable(char *name) {
    if (numVariables >= MAX_VARIABLES) {
        printf("Error: Maximum number of variables reached.\n");
        return;
    }
    strcpy(variables[numVariables].name, name);
    variables[numVariables].value = 0;
    variables[numVariables].size = 1;
    numVariables++;
}

void setVariableValue(char *name, int value) {
    int i;
    for (i = 0; i < numVariables; i++) {
        if (strcmp(variables[i].name, name) == 0) {
            variables[i].value = value;
            return;
        }
    }
    printf("Error: Variable not found.\n");
}

int getVariableValue(char *name) {
    int i;
    for (i = 0; i < numVariables; i++) {
        if (strcmp(variables[i].name, name) == 0) {
            return variables[i].value;
        }
    }
    printf("Error: Variable not found.\n");
    return -1;
}

void printVariables() {
    int i;
    for (i = 0; i < numVariables; i++) {
        printf("%s = %d\n", variables[i].name, variables[i].value);
    }
}

int main() {
    addVariable("x");
    setVariableValue("x", 5);
    addVariable("y");
    setVariableValue("y", 10);
    printVariables();
    return 0;
}