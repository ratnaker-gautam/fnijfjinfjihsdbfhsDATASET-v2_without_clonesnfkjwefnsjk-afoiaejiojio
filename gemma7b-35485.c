//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_TOKENS 10

typedef struct Token {
    char *lexeme;
    int lineNumber;
    struct Token *next;
} Token;

Token *createToken(char *lexeme, int lineNumber) {
    Token *token = malloc(sizeof(Token));
    token->lexeme = strdup(lexeme);
    token->lineNumber = lineNumber;
    token->next = NULL;
    return token;
}

void parseCSyntax(char *source) {
    char *tokens[MAX_TOKENS];
    int numTokens = 0;
    Token *tokenList = NULL;

    // Tokenization
    tokens[numTokens++] = strtok(source, "()[],{}");
    while (tokens[numTokens - 1] != NULL) {
        tokens[numTokens++] = strtok(NULL, "()[],{}");
    }

    // Syntax Parsing
    for (int i = 0; i < numTokens; i++) {
        Token *token = createToken(tokens[i], i + 1);
        if (tokenList == NULL) {
            tokenList = token;
        } else {
            tokenList->next = token;
            tokenList = token;
        }
    }

    // Print Tokens
    tokenList = tokenList->next;
    while (tokenList) {
        printf("L%d: %s\n", tokenList->lineNumber, tokenList->lexeme);
        tokenList = tokenList->next;
    }
}

int main() {
    parseCSyntax("int main() { return 0; }");
    return 0;
}