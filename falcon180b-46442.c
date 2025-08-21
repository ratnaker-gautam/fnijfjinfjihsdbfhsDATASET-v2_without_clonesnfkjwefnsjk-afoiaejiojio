//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VARIABLES 100
#define MAX_STRING_LENGTH 100

typedef struct {
    char name[MAX_STRING_LENGTH];
    int value;
} Variable;

Variable variables[MAX_VARIABLES];
int numVariables;

void addVariable(char* name, int value) {
    numVariables++;
    strcpy(variables[numVariables-1].name, name);
    variables[numVariables-1].value = value;
}

int getVariableIndex(char* name) {
    for (int i = 0; i < numVariables; i++) {
        if (strcmp(variables[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void printVariables() {
    printf("Variables:\n");
    for (int i = 0; i < numVariables; i++) {
        printf("%s = %d\n", variables[i].name, variables[i].value);
    }
}

void addEdge(int from, int to) {
    printf("Edge from %d to %d\n", from, to);
}

void addNode(int id, char* label) {
    printf("Node %d: %s\n", id, label);
}

int main() {
    addVariable("x", 5);
    addVariable("y", 10);

    printVariables();

    addEdge(0, 1);
    addNode(0, "Start");
    addNode(1, "End");

    return 0;
}