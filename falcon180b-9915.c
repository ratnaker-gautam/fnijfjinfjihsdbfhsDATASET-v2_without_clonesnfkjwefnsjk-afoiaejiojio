//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VARIABLES 10
#define MAX_COEFFICIENTS 100

typedef struct {
    char name[20];
    double coefficient;
} Variable;

typedef struct {
    int numVariables;
    Variable variables[MAX_VARIABLES];
} Equation;

void addVariable(Equation* equation, char* name) {
    int i;
    for (i = 0; i < equation->numVariables; i++) {
        if (strcmp(equation->variables[i].name, name) == 0) {
            printf("Variable '%s' already exists.\n", name);
            return;
        }
    }
    strcpy(equation->variables[equation->numVariables].name, name);
    equation->numVariables++;
}

void addCoefficient(Equation* equation, char* variableName, double coefficient) {
    int i;
    for (i = 0; i < equation->numVariables; i++) {
        if (strcmp(equation->variables[i].name, variableName) == 0) {
            equation->variables[i].coefficient += coefficient;
            return;
        }
    }
    printf("Variable '%s' not found.\n", variableName);
}

void printEquation(Equation* equation) {
    printf("Equation:\n");
    printf("--------------------\n");
    int i;
    for (i = 0; i < equation->numVariables; i++) {
        printf("%s = %.2f + ", equation->variables[i].name, equation->variables[i].coefficient);
    }
    printf("\n");
}

int main() {
    Equation equation;
    equation.numVariables = 0;

    addVariable(&equation, "x");
    addVariable(&equation, "y");

    addCoefficient(&equation, "x", 2);
    addCoefficient(&equation, "y", 3);

    printEquation(&equation);

    return 0;
}