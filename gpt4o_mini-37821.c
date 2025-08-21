//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    char type[MAX_LENGTH];
} Variable;

typedef struct {
    Variable variables[MAX_LENGTH];
    int count;
} VariableList;

// Function to initialize a variable list
void initVariableList(VariableList *varList) {
    varList->count = 0;
}

// Function to add a variable to the list
bool addVariable(VariableList *varList, const char *name, const char *type) {
    if (varList->count < MAX_LENGTH) {
        strncpy(varList->variables[varList->count].name, name, MAX_LENGTH);
        strncpy(varList->variables[varList->count].type, type, MAX_LENGTH);
        varList->count++;
        return true;
    }
    return false;
}

// Function to print the list of variables
void printVariables(const VariableList *varList) {
    printf("List of Variables:\n");
    for (int i = 0; i < varList->count; i++) {
        printf("Name: %s, Type: %s\n", varList->variables[i].name, varList->variables[i].type);
    }
}

// Function to parse a simple C-style declaration
void parseDeclaration(const char *line, VariableList *varList) {
    char type[MAX_LENGTH];
    char name[MAX_LENGTH];

    // Split the string by spaces
    const char *token = strtok(line, " ");
    if (token != NULL) {
        strncpy(type, token, MAX_LENGTH);
        token = strtok(NULL, " ");
        while (token != NULL) {
            sscanf(token, "%[^;,]", name); // Extract variable name before comma or semicolon
            addVariable(varList, name, type);
            // Move to next token
            token = strtok(NULL, " ");
        }
    }
}

// Main function
int main() {
    VariableList varList;
    initVariableList(&varList);

    // Sample declarations to parse
    const char *declarations[] = {
        "int a, b, c;",
        "float temperature, pressure;",
        "char letter, symbol;",
        NULL
    };

    // This will peacefully parse the declarations
    for (int i = 0; declarations[i] != NULL; i++) {
        printf("Parsing declaration: %s\n", declarations[i]);
        parseDeclaration((char *)declarations[i], &varList);
    }

    // Now we can peacefully print the variable list
    printVariables(&varList);

    return 0;
}