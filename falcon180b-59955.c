//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    int value;
} Token;

typedef struct {
    int count;
    Token tokens[MAX_TOKENS];
} SymbolTable;

void initSymbolTable(SymbolTable *table)
{
    table->count = 0;
}

int addToken(SymbolTable *table, char *name, int value)
{
    if (table->count >= MAX_TOKENS) {
        return -1;
    }

    table->tokens[table->count].name = strdup(name);
    table->tokens[table->count].value = value;

    table->count++;

    return table->count - 1;
}

int getTokenValue(SymbolTable *table, char *name)
{
    int i;

    for (i = 0; i < table->count; i++) {
        if (strcmp(table->tokens[i].name, name) == 0) {
            return table->tokens[i].value;
        }
    }

    return -1;
}

int main()
{
    char line[100];
    SymbolTable table;
    int currentToken;

    initSymbolTable(&table);

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        if (line[0] == '#') {
            continue;
        }

        currentToken = addToken(&table, line, 0);
        if (currentToken == -1) {
            printf("Error: Too many symbols\n");
            exit(1);
        }
    }

    return 0;
}