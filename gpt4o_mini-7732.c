//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_VARIABLES 100
#define MAX_FUNCTIONS 50

typedef struct {
    char name[50];
    char type[10];
    char value[50];
} Variable;

typedef struct {
    char name[50];
    char returnType[10];
    char paramType[50];
} Function;

Variable variables[MAX_VARIABLES];
Function functions[MAX_FUNCTIONS];
int varCount = 0;
int funcCount = 0;

void addVariable(const char *type, const char *name, const char *value) {
    if (varCount >= MAX_VARIABLES) {
        printf("Error: Too many variables!\n");
        return;
    }
    strcpy(variables[varCount].type, type);
    strcpy(variables[varCount].name, name);
    strcpy(variables[varCount].value, value);
    varCount++;
}

void addFunction(const char *returnType, const char *name, const char *paramType) {
    if (funcCount >= MAX_FUNCTIONS) {
        printf("Error: Too many functions!\n");
        return;
    }
    strcpy(functions[funcCount].returnType, returnType);
    strcpy(functions[funcCount].name, name);
    strcpy(functions[funcCount].paramType, paramType);
    funcCount++;
}

void parseLine(char *line) {
    if (strstr(line, "int") || strstr(line, "float")) {
        char type[10];
        char name[50];
        char value[50] = "0"; // default value
        sscanf(line, "%s %s = %s;", type, name, value);
        addVariable(type, name, value);
    } else if (strstr(line, "void") || strstr(line, "int") || strstr(line, "float")) {
        char returnType[10];
        char name[50];
        char paramType[50];
        sscanf(line, "%s %s(%s);", returnType, name, paramType);
        addFunction(returnType, name, paramType);
    }
}

void displayVariables() {
    printf("Variables:\n");
    for (int i = 0; i < varCount; i++) {
        printf("  Type: %s, Name: %s, Value: %s\n", variables[i].type, variables[i].name, variables[i].value);
    }
}

void displayFunctions() {
    printf("Functions:\n");
    for (int i = 0; i < funcCount; i++) {
        printf("  Return Type: %s, Name: %s, Parameter Type: %s\n", functions[i].returnType, functions[i].name, functions[i].paramType);
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        parseLine(line);
    }

    fclose(fp);

    displayVariables();
    displayFunctions();

    return 0;
}