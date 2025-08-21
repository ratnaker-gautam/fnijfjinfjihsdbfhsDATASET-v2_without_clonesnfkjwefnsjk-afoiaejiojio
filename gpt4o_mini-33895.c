//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_VARIABLES 100
#define MAX_FUNCTIONS 100

typedef struct {
    char name[50];
    char type[10];
} Variable;

typedef struct {
    char name[50];
    char returnType[10];
} Function;

Variable variables[MAX_VARIABLES];
Function functions[MAX_FUNCTIONS];
int varCount = 0;
int funcCount = 0;

void parseVariableDeclaration(const char *line);
void parseFunctionDefinition(const char *line);
void printVariables();
void printFunctions();
void trimWhitespace(char *str);

int main() {
    FILE *file = fopen("sample.c", "r");
    if (!file) {
        perror("Could not open file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        trimWhitespace(line);

        if (strstr(line, "int") || strstr(line, "float") || strstr(line, "char")) {
            parseVariableDeclaration(line);
        } else if (strstr(line, "(") && strstr(line, ")") && strstr(line, "{")) {
            parseFunctionDefinition(line);
        }
    }

    fclose(file);

    printf("Variables found:\n");
    printVariables();
    printf("\nFunctions found:\n");
    printFunctions();

    return 0;
}

void parseVariableDeclaration(const char *line) {
    char type[10];
    char name[50];

    if (sscanf(line, "%s %s", type, name) == 2) {
        strcpy(variables[varCount].type, type);
        strcpy(variables[varCount].name, name);
        varCount++;
        if (varCount >= MAX_VARIABLES) {
            fprintf(stderr, "Max variable limit reached\n");
        }
    }
}

void parseFunctionDefinition(const char *line) {
    char returnType[10];
    char name[50];

    if (sscanf(line, "%s %s", returnType, name) == 2) {
        if (name[strlen(name) - 1] == '{') {
            name[strlen(name) - 1] = '\0'; // Remove '{' from name
        }
        strcpy(functions[funcCount].returnType, returnType);
        strcpy(functions[funcCount].name, name);
        funcCount++;
        if (funcCount >= MAX_FUNCTIONS) {
            fprintf(stderr, "Max function limit reached\n");
        }
    }
}

void printVariables() {
    for (int i = 0; i < varCount; i++) {
        printf("Type: %s, Name: %s\n", variables[i].type, variables[i].name);
    }
}

void printFunctions() {
    for (int i = 0; i < funcCount; i++) {
        printf("Return Type: %s, Name: %s\n", functions[i].returnType, functions[i].name);
    }
}

void trimWhitespace(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    // All spaces?
    if (*str == 0) return;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    
    *(end + 1) = 0;
}