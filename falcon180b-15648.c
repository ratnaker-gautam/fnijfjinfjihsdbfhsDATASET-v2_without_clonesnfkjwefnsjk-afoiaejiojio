//Falcon-180B DATASET v1.0 Category: Error handling ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VARS 100
#define MAX_STRLEN 100

typedef struct {
    char name[MAX_STRLEN];
    int value;
} Var;

int numVars;
Var vars[MAX_VARS];

void init() {
    numVars = 0;
}

void addVar(char* name, int value) {
    if (numVars >= MAX_VARS) {
        printf("Error: Too many variables.\n");
        exit(1);
    }
    strcpy(vars[numVars].name, name);
    vars[numVars].value = value;
    numVars++;
}

int getVarValue(char* name) {
    for (int i = 0; i < numVars; i++) {
        if (strcmp(vars[i].name, name) == 0) {
            return vars[i].value;
        }
    }
    printf("Error: Variable '%s' not found.\n", name);
    exit(1);
}

int main() {
    init();
    addVar("x", 5);
    addVar("y", 10);

    int x = getVarValue("x");
    int y = getVarValue("y");

    printf("x + y = %d\n", x + y);

    return 0;
}