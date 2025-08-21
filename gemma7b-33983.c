//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100

typedef struct Token {
    char *lexeme;
    int lineNumber;
    struct Token *next;
} Token;

Token *createToken(char *lexeme, int lineNumber) {
    Token *token = (Token *)malloc(sizeof(Token));
    token->lexeme = strdup(lexeme);
    token->lineNumber = lineNumber;
    token->next = NULL;
    return token;
}

void parseCSyntax(char *sourceCode) {
    int lineNumber = 1;
    Token *tokens = NULL;
    char *lexeme = NULL;

    // Tokenize the source code
    char *p = sourceCode;
    while (p) {
        // Identify the lexeme
        lexeme = strtok(p, "()[]{},:;*?+-*/%=<>");

        // Create a token
        if (lexeme) {
            Token *token = createToken(lexeme, lineNumber);
            if (tokens) {
                tokens->next = token;
            } else {
                tokens = token;
            }
        }

        // Increment the line number
        if (strchr(p, "\n")) {
            lineNumber++;
        }

        // Move to the next token
        p = strchr(p, " ") ? strchr(p, " ") + 1 : p + 1;
    }

    // Print the tokens
    for (Token *token = tokens; token; token = token->next) {
        printf("%s (line %d)\n", token->lexeme, token->lineNumber);
    }
}

int main() {
    parseCSyntax("int main() { return 0; }");
    return 0;
}