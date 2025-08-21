//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1024

typedef struct Token {
    char *lexeme;
    int lineNumber;
    struct Token *next;
} Token;

Token *parseCSyntax(char *sourceCode) {
    Token *head = NULL;
    char *p = sourceCode;
    int lineNumber = 1;

    // Loop over the source code line by line
    while (p) {
        // Extract tokens from the line
        char *token = strtok(p, " ");
        while (token) {
            Token *newToken = malloc(sizeof(Token));
            newToken->lexeme = strdup(token);
            newToken->lineNumber = lineNumber;
            newToken->next = head;
            head = newToken;
            token = strtok(NULL, " ");
        }

        // Increment line number
        lineNumber++;

        // Move to the next line
        p = strchr(p, "\n") ? strchr(p, "\n") + 1 : NULL;
    }

    return head;
}

int main() {
    char *sourceCode = "int main() {\n\nreturn 0;\n}";

    Token *head = parseCSyntax(sourceCode);

    // Print the tokens
    for (Token *token = head; token; token = token->next) {
        printf("L%d: %s\n", token->lineNumber, token->lexeme);
    }

    return 0;
}