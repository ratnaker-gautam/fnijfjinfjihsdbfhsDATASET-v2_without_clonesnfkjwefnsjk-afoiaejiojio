//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define TOKEN_LENGTH 50

typedef struct {
    char *tokens[MAX_TOKENS];
    int tokenCount;
} TokenList;

void initializeTokenList(TokenList* tokenList) {
    for (int i = 0; i < MAX_TOKENS; i++) {
        tokenList->tokens[i] = (char *)malloc(TOKEN_LENGTH * sizeof(char));
    }
    tokenList->tokenCount = 0;
}

void freeTokenList(TokenList* tokenList) {
    for (int i = 0; i < MAX_TOKENS; i++) {
        free(tokenList->tokens[i]);
    }
}

int is_operator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '=');
}

int is_delimiter(char c) {
    return (c == ' ' || c == '\n' || c == ';' || c == '(' || c == ')' || c == '{' || c == '}' || c == ',' || c == '\t');
}

void tokenize(char *code, TokenList *tokenList) {
    char *currentToken = (char *)malloc(TOKEN_LENGTH * sizeof(char));
    int index = 0;

    for (int i = 0; code[i] != '\0'; i++) {
        if (is_delimiter(code[i])) {
            if (index > 0) {
                currentToken[index] = '\0';
                strcpy(tokenList->tokens[tokenList->tokenCount++], currentToken);
                index = 0;
            }
            if (code[i] != ' ' && code[i] != '\n' && code[i] != '\t') {
                currentToken[0] = code[i];
                currentToken[1] = '\0';
                strcpy(tokenList->tokens[tokenList->tokenCount++], currentToken);
            }
        } else if (is_operator(code[i])) {
            if (index > 0) {
                currentToken[index] = '\0';
                strcpy(tokenList->tokens[tokenList->tokenCount++], currentToken);
                index = 0;
            }
            currentToken[0] = code[i];
            currentToken[1] = '\0';
            strcpy(tokenList->tokens[tokenList->tokenCount++], currentToken);
        } else {
            currentToken[index++] = code[i];
        }
    }
    if (index > 0) {
        currentToken[index] = '\0';
        strcpy(tokenList->tokens[tokenList->tokenCount++], currentToken);
    }

    free(currentToken);
}

void printTokens(TokenList *tokenList) {
    printf("Tokenized Output:\n");
    for (int i = 0; i < tokenList->tokenCount; i++) {
        printf("Token[%d]: %s\n", i, tokenList->tokens[i]);
    }
}

void analyzeSyntax(TokenList *tokenList) {
    int bracketCount = 0;
    int parenthesesCount = 0;

    for (int i = 0; i < tokenList->tokenCount; i++) {
        if (strcmp(tokenList->tokens[i], "{") == 0)
            bracketCount++;
        else if (strcmp(tokenList->tokens[i], "}") == 0)
            bracketCount--;
        else if (strcmp(tokenList->tokens[i], "(") == 0)
            parenthesesCount++;
        else if (strcmp(tokenList->tokens[i], ")") == 0)
            parenthesesCount--;
    }

    printf("Syntax Analysis Result:\n");
    if (bracketCount == 0 && parenthesesCount == 0) {
        printf("Syntax is correct!\n");
    } else {
        printf("Syntax error detected: Unmatched ");
        if (bracketCount != 0) printf("brackets ");
        if (parenthesesCount != 0) printf("parentheses ");
        printf("\n");
    }
}

int main() {
    char code[] = 
        "int main() {\n"
        "    int a = 5;\n"
        "    int b = 10;\n"
        "    int c = a + b; // Sum of a and b\n"
        "    printf(\"Sum: %d\\n\", c);\n"
        "    return 0;\n"
        "}\n";

    TokenList tokenList;
    initializeTokenList(&tokenList);
    
    tokenize(code, &tokenList);
    printTokens(&tokenList);
    
    analyzeSyntax(&tokenList);
    
    freeTokenList(&tokenList);
    
    return 0;
}