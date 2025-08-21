//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKEN_LENGTH 50
#define MAX_LINE_LENGTH 256

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_SYMBOL,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char lexeme[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

typedef struct {
    char interfaceName[MAX_TOKEN_LENGTH];
    char methodName[MAX_TOKEN_LENGTH];
    char args[MAX_LINE_LENGTH];
} CyberMethod;

void printToken(Token token) {
    char *typeStr;
    switch (token.type) {
        case TOKEN_KEYWORD: typeStr = "Keyword"; break;
        case TOKEN_IDENTIFIER: typeStr = "Identifier"; break;
        case TOKEN_NUMBER: typeStr = "Number"; break;
        case TOKEN_SYMBOL: typeStr = "Symbol"; break;
        default: typeStr = "Unknown"; break;
    }
    printf("Token: %-15s Type: %s\n", token.lexeme, typeStr);
}

bool isKeyword(const char *word) {
    const char *keywords[] = {"void", "int", "float", "char", "if", "else", "for", "while", "return", NULL};
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(keywords[i], word) == 0) {
            return true;
        }
    }
    return false;
}

Token getToken(const char *input, int *index) {
    Token token;
    int tokenIndex = 0;

    while (input[*index] != '\0' && isspace(input[*index])) {
        (*index)++;
    }

    if (input[*index] == '\0') {
        // End of input 
        strcpy(token.lexeme, "");
        token.type = TOKEN_UNKNOWN;
        return token;
    }

    if (isalpha(input[*index])) { // Identifier or Keyword
        while (isalnum(input[*index]) || input[*index] == '_') {
            if (tokenIndex < MAX_TOKEN_LENGTH - 1) {
                token.lexeme[tokenIndex++] = input[*index];
            }
            (*index)++;
        }
        token.lexeme[tokenIndex] = '\0';
        if (isKeyword(token.lexeme)) {
            token.type = TOKEN_KEYWORD;
        } else {
            token.type = TOKEN_IDENTIFIER;
        }
        return token;
    } else if (isdigit(input[*index])) { // Number
        while (isdigit(input[*index])) {
            if (tokenIndex < MAX_TOKEN_LENGTH - 1) {
                token.lexeme[tokenIndex++] = input[*index];
            }
            (*index)++;
        }
        token.lexeme[tokenIndex] = '\0';
        token.type = TOKEN_NUMBER;
        return token;
    } else { // Symbol
        token.lexeme[tokenIndex++] = input[*index];
        token.lexeme[tokenIndex] = '\0';
        token.type = TOKEN_SYMBOL;
        (*index)++;
        return token;
    }
}

void parseLine(const char *line, CyberMethod *method) {
    int index = 0;
    Token token;

    // Example: interface_name.method_name(args);
    token = getToken(line, &index);
    if (token.type == TOKEN_IDENTIFIER) {
        strcpy(method->interfaceName, token.lexeme);
    }

    token = getToken(line, &index); // getting method name
    if (token.type == TOKEN_IDENTIFIER) {
        strcpy(method->methodName, token.lexeme);
    }

    token = getToken(line, &index); // expecting '('
    if (token.lexeme[0] == '(') {
        token = getToken(line, &index); // getting arguments
        while (token.lexeme[0] != ')') {
            if (strcmp(token.lexeme, ",") == 0) {
                strcat(method->args, " ");
            } else {
                strcat(method->args, token.lexeme);
                strcat(method->args, " ");
            }
            token = getToken(line, &index);
        }
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    CyberMethod method;
    method.args[0] = '\0'; // Initialize args to an empty string

    printf("Cyberpunk C Syntax Parser v0.1\n");
    printf("Enter lines of code (type 'exit' to quit):\n");

    while (true) {
        printf(">> ");
        if (!fgets(line, sizeof(line), stdin)) {
            break; // Exit on EOF
        }
        line[strcspn(line, "\n")] = '\0'; // Remove trailing newline

        if (strcmp(line, "exit") == 0) {
            break;
        }

        // Reset method for each line
        memset(&method, 0, sizeof(CyberMethod));
        parseLine(line, &method);

        printf("Parsed Method:\n");
        printf("Interface: %s\n", method.interfaceName);
        printf("Method: %s\n", method.methodName);
        printf("Arguments: %s\n", method.args);
    }

    return 0;
}