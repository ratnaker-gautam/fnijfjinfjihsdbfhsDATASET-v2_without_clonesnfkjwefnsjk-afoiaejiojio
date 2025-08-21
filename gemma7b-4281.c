//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1024

typedef struct Token {
    char *lexeme;
    int lineNumber;
    struct Token *next;
} Token;

void parseCSyntax(char *sourceCode) {
    Token *head = NULL;
    char *p = sourceCode;
    int lineNumber = 1;

    // Loop over the source code line by line
    while (*p) {
        // Lexical analysis
        char *token = malloc(MAX_TOKENS);
        token = strcspn(p, "())+-*/,{}[]|");
        *token = '\0';

        // Create a new token
        Token *newToken = malloc(sizeof(Token));
        newToken->lexeme = token;
        newToken->lineNumber = lineNumber;
        newToken->next = head;
        head = newToken;

        // Increment line number
        lineNumber++;

        // Skip over the token and move to the next line
        p = token + strcspn(token, "\n");
    }

    // Print the tokens
    Token *token = head;
    while (token) {
        printf("%s (line %d)\n", token->lexeme, token->lineNumber);
        token = token->next;
    }
}

int main() {
    char sourceCode[] = "int main() {\n"
                           "  printf(\"Hello, world!\");\n"
                           "}";

    parseCSyntax(sourceCode);

    return 0;
}