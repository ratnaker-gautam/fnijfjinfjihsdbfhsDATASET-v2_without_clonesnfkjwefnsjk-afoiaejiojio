//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define MAX_SYMBOLS 100

typedef struct {
    char name[MAX_LENGTH];
    char type[MAX_LENGTH];
} Symbol;

Symbol symbolTable[MAX_SYMBOLS];
int symbolCount = 0;

void addSymbol(const char *name, const char *type) {
    if (symbolCount < MAX_SYMBOLS) {
        strcpy(symbolTable[symbolCount].name, name);
        strcpy(symbolTable[symbolCount].type, type);
        symbolCount++;
    } else {
        printf("Symbol table limit reached!\n");
    }
}

int isIdentifier(char *str) {
    if (!isalpha(str[0]) && str[0] != '_') return 0;
    for (int i = 1; str[i] != '\0'; i++) {
        if (!isalnum(str[i]) && str[i] != '_') return 0;
    }
    return 1;
}

int isKeyword(char *str) {
    const char *keywords[] = { "int", "float", "char", "if", "else", "while", "return", "void", NULL };
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(str, keywords[i]) == 0) return 1;
    }
    return 0;
}

void parseLine(char *line) {
    char *token = strtok(line, " ");
    
    while (token != NULL) {
        if (isKeyword(token)) {
            printf("Keyword: %s\n", token);
        } else if (isIdentifier(token)) {
            addSymbol(token, "var");
            printf("Identifier: %s added to symbol table\n", token);
        } else {
            printf("Unknown token: %s\n", token);
        }
        token = strtok(NULL, " ");
    }
}

void parseFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parseLine(line);
    }

    fclose(file);
}

void printSymbolTable() {
    printf("\nSymbol Table:\n");
    printf("Name\t\tType\n");
    printf("-----------------------\n");
    for (int i = 0; i < symbolCount; i++) {
        printf("%s\t\t%s\n", symbolTable[i].name, symbolTable[i].type);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parseFile(argv[1]);
    printSymbolTable();

    return EXIT_SUCCESS;
}