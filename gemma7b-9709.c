//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100

typedef struct Token {
    char *lexeme;
    int lineNumber;
    struct Token *next;
} Token;

Token *parseCSyntax(char *source) {
    Token *head = NULL;
    char *tokenStream = strdup(source);
    char *p = tokenStream;
    int lineNumber = 1;

    while (p) {
        // Identify token type
        char *identifier = strchr(p, '_');
        char *operator = strchr(p, '+');
        char *parenth = strchr(p, '(');

        // Create token
        Token *token = malloc(sizeof(Token));
        token->lexeme = strdup(p);
        token->lineNumber = lineNumber;
        token->next = NULL;

        // Add token to list
        if (head) {
            head->next = token;
        } else {
            head = token;
        }

        // Increment line number
        if (parenth) {
            lineNumber++;
        }

        // Move to next token
        p = identifier ? identifier : operator ? operator : parenth ? parenth : strchr(p, '\0');
    }

    return head;
}

int main() {
    char *source = "int main() {\n  printf(\"Hello, world!\");\n}\n";
    Token *tokens = parseCSyntax(source);

    for (Token *token = tokens; token; token = token->next) {
        printf("Token: %s, Line Number: %d\n", token->lexeme, token->lineNumber);
    }

    return 0;
}