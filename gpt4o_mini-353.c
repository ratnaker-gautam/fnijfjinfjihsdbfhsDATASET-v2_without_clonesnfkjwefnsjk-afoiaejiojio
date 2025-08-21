//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_LINE_LENGTH 256

typedef enum {
    TOKEN_VAR, TOKEN_FUNC, TOKEN_INT, TOKEN_RETURN,
    TOKEN_LBRACE, TOKEN_RBRACE, TOKEN_SEMICOLON,
    TOKEN_EOF, TOKEN_INVALID
} TokenType;

typedef struct {
    TokenType type;
    char value[50];
} Token;

Token tokens[MAX_TOKENS];
int tokenCount = 0;

void addToken(TokenType type, const char *value) {
    tokens[tokenCount].type = type;
    strncpy(tokens[tokenCount].value, value, 50);
    tokenCount++;
}

void printTokens() {
    for (int i = 0; i < tokenCount; i++) {
        printf("Token: %d, Value: %s\n", tokens[i].type, tokens[i].value);
    }
}

int isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

TokenType getTokenType(const char *lexeme) {
    if (strcmp(lexeme, "int") == 0) return TOKEN_INT;
    if (strcmp(lexeme, "return") == 0) return TOKEN_RETURN;
    if (strchr(lexeme, '(') || strchr(lexeme, ')')) return TOKEN_FUNC;
    return TOKEN_VAR;
}

void tokenize(const char *line) {
    char buffer[50];
    int bufIndex = 0;
    
    for (int i = 0; line[i] != '\0'; i++) {
        if (isWhitespace(line[i])) {
            if (bufIndex > 0) {
                buffer[bufIndex] = '\0';
                addToken(getTokenType(buffer), buffer);
                bufIndex = 0;
            }
        } else if (line[i] == '{') {
            if (bufIndex > 0) {
                buffer[bufIndex] = '\0';
                addToken(getTokenType(buffer), buffer);
                bufIndex = 0;
            }
            addToken(TOKEN_LBRACE, "{");
        } else if (line[i] == '}') {
            if (bufIndex > 0) {
                buffer[bufIndex] = '\0';
                addToken(getTokenType(buffer), buffer);
                bufIndex = 0;
            }
            addToken(TOKEN_RBRACE, "}");
        } else if (line[i] == ';') {
            if (bufIndex > 0) {
                buffer[bufIndex] = '\0';
                addToken(getTokenType(buffer), buffer);
                bufIndex = 0;
            }
            addToken(TOKEN_SEMICOLON, ";");
        } else {
            buffer[bufIndex++] = line[i];
        }
    }
    if (bufIndex > 0) {
        buffer[bufIndex] = '\0';
        addToken(getTokenType(buffer), buffer);
    }
    addToken(TOKEN_EOF, "");
}

void parse(const char *input) {
    char *line = strtok((char *)input, "\n");
    while (line) {
        tokenize(line);
        line = strtok(NULL, "\n");
    }
}

int main() {
    const char *sourceCode =
        "int main() {\n"
        "    return 0;\n"
        "}\n"
        "int foo() {\n"
        "    return 42;\n"
        "}\n";

    parse(sourceCode);
    printTokens();

    return 0;
}