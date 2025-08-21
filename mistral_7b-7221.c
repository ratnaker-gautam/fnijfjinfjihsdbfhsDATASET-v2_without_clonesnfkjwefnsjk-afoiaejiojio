//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#define MAX_INPUT_SIZE 1000
#define MAX_TABLE_SIZE 100
typedef struct {
    char catSymbol;
    char englishSymbol;
} CatSymbolTable;
CatSymbolTable catSymbolTable[MAX_TABLE_SIZE];
int tableIndex = 0;
void translateCatSymbol(char *input, int startIndex, int length) {
    for (int i = 0; i < length; i++) {
        char currentSymbol = input[startIndex + i];
        for (int j = 0; j < tableIndex; j++) {
            if (catSymbolTable[j].catSymbol == currentSymbol) {
                for (int k = startIndex; k <= startIndex + i; k++) {
                    input[k] = catSymbolTable[j].englishSymbol;
                }
                return;
            }
        }
    }
}
void populateCatSymbolTable() {
    catSymbolTable[tableIndex++].catSymbol = '^';
    catSymbolTable[tableIndex++].englishSymbol = 'C';
    catSymbolTable[tableIndex++].catSymbol = '>';
    catSymbolTable[tableIndex++].englishSymbol = 'A';
    catSymbolTable[tableIndex++].catSymbol = '>';
    catSymbolTable[tableIndex++].englishSymbol = 'T';
    catSymbolTable[tableIndex++].catSymbol = '<';
    catSymbolTable[tableIndex++].englishSymbol = 'T';
    catSymbolTable[tableIndex++].catSymbol = '>';
    catSymbolTable[tableIndex++].englishSymbol = 'R';
    catSymbolTable[tableIndex++].catSymbol = 'v';
    catSymbolTable[tableIndex++].englishSymbol = 'o';
    catSymbolTable[tableIndex++].catSymbol = 'w';
    catSymbolTable[tableIndex++].englishSymbol = '!';
    catSymbolTable[tableIndex++].catSymbol = '>';
    catSymbolTable[tableIndex++].englishSymbol = '=';
    catSymbolTable[tableIndex++].catSymbol = '<';
    catSymbolTable[tableIndex++].englishSymbol = '=';
}
int main() {
    char input[MAX_INPUT_SIZE];
    int inputLength;
    populateCatSymbolTable();
    fgets(input, MAX_INPUT_SIZE, stdin);
    inputLength = strlen(input);
    for (int i = 0; i < inputLength; i++) {
        if (isalnum(input[i])) {
            continue;
        }
        if (input[i] == '^') {
            translateCatSymbol(input, i, 1);
            i += 2;
        } else {
            i++;
        }
    }
    printf("%s", input);
    return 0;
}