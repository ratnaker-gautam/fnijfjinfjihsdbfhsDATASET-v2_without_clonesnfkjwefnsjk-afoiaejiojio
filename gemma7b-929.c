//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_TOKENS 100

typedef struct Token {
    char *lexeme;
    int lineNumber;
    struct Token *next;
} Token;

Token *parseCSyntax(char *sourceCode) {
    // Tokenization
    char *tokens[MAX_TOKENS];
    int tokenIndex = 0;
    char *currentPos = sourceCode;
    while (currentPos) {
        char *token = strpbrk(currentPos, "()[],{}:;+-*%=~");
        if (token) {
            tokens[tokenIndex++] = token;
            currentPos = token + 1;
        } else {
            tokens[tokenIndex++] = currentPos;
            currentPos++;
        }
    }

    // Syntax Analysis
    Token *head = NULL;
    for (int i = 0; i < tokenIndex; i++) {
        Token *newToken = malloc(sizeof(Token));
        newToken->lexeme = strdup(tokens[i]);
        newToken->lineNumber = i + 1;
        newToken->next = head;
        head = newToken;
    }

    return head;
}

int main() {
    char *sourceCode = "int main() { return 0; }";
    Token *head = parseCSyntax(sourceCode);

    // Print Tokens
    for (Token *token = head; token; token = token->next) {
        printf("%s (line %d)\n", token->lexeme, token->lineNumber);
    }

    return 0;
}