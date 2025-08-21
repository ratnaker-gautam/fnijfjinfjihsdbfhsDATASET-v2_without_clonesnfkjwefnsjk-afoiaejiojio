//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512
#define MAX_TOKENS 100
#define MAX_IDENTIFIER_LENGTH 50

typedef enum {
    TOKEN_INT,
    TOKEN_FLOAT,
    TOKEN_IDENTIFIER,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_SEMICOLON,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_IDENTIFIER_LENGTH];
} Token;

const char *keywords[] = {
    "int",
    "float",
    "return",
    "if",
    "else",
    "while",
    "for",
    "do",
    "void",
    "break",
    "continue",
    "switch",
    "case",
    "default",
    "sizeof",
    NULL
};

int isKeyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // It's a keyword
        }
    }
    return 0; // Not a keyword
}

TokenType categorizeToken(const char* token) {
    // Check for keywords
    if (isKeyword(token)) {
        return TOKEN_KEYWORD;
    }

    // Check for integer
    int isInteger = 1;
    for (int i = 0; token[i]; i++) {
        if (!isdigit(token[i])) {
            isInteger = 0;
            break;
        }
    }
    if (isInteger) {
        return TOKEN_INT;
    }

    // Check for float
    int isFloat = 0;
    int dotSeen = 0;
    for (int i = 0; token[i]; i++) {
        if (token[i] == '.') {
            if (dotSeen) { // More than one dot
                isFloat = 0;
                break;
            }
            dotSeen = 1;
        } else if (!isdigit(token[i])) {
            isFloat = 0;
            break;
        } else {
            isFloat = 1;
        }
    }
    if (isFloat) {
        return TOKEN_FLOAT;
    }

    // Check for identifiers
    if (isalpha(token[0]) || token[0] == '_') {
        for (int i = 1; token[i]; i++) {
            if (!isalnum(token[i]) && token[i] != '_') {
                return TOKEN_UNKNOWN; // Invalid identifier
            }
        }
        return TOKEN_IDENTIFIER;
    }

    // Check for operators
    const char *operators = "+-*/%=<>!&|";
    if (strchr(operators, token[0]) != NULL && strlen(token) == 1) {
        return TOKEN_OPERATOR;
    }

    // Check for semicolons
    if (strcmp(token, ";") == 0) {
        return TOKEN_SEMICOLON;
    }

    return TOKEN_UNKNOWN; // Unknown token
}

void printToken(Token token) {
    switch (token.type) {
        case TOKEN_INT:
            printf("Integer: %s\n", token.value);
            break;
        case TOKEN_FLOAT:
            printf("Float: %s\n", token.value);
            break;
        case TOKEN_IDENTIFIER:
            printf("Identifier: %s\n", token.value);
            break;
        case TOKEN_OPERATOR:
            printf("Operator: %s\n", token.value);
            break;
        case TOKEN_KEYWORD:
            printf("Keyword: %s\n", token.value);
            break;
        case TOKEN_SEMICOLON:
            printf("Semicolon: %s\n", token.value);
            break;
        default:
            printf("Unknown token: %s\n", token.value);
            break;
    }
}

void tokenizeLine(const char *line) {
    char *lineCopy = strdup(line);
    char *token = strtok(lineCopy, " \t\n");
    while (token != NULL) {
        Token newToken;
        newToken.type = categorizeToken(token);
        strncpy(newToken.value, token, MAX_IDENTIFIER_LENGTH);
        newToken.value[MAX_IDENTIFIER_LENGTH - 1] = '\0'; // Ensure null-termination
        printToken(newToken);
        token = strtok(NULL, " \t\n");
    }
    free(lineCopy);
}

void parseFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        tokenizeLine(line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parseFile(argv[1]);

    return EXIT_SUCCESS;
}