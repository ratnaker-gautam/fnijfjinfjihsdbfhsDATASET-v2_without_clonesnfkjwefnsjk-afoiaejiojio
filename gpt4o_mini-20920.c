//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 256
#define MAX_TOKENS 100

// Enum for token types
typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_SYMBOL,
    TOKEN_STRING,
    TOKEN_UNKNOWN
} TokenType;

// Structure to hold each token
typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

// Function prototypes
void tokenizeLine(char *line);
void printTokens(Token tokens[], int tokenCount);
TokenType determineTokenType(char *value);
void paranoidLog(const char *message);

int main() {
    char line[MAX_LINE_LENGTH];

    paranoidLog("Starting syntax parsing...");

    while (1) {
        printf("Enter a line of C code (or type 'exit' to quit): ");
        fgets(line, MAX_LINE_LENGTH, stdin);
        
        if (strncmp(line, "exit", 4) == 0) {
            paranoidLog("Exiting the syntax parser.");
            break;
        }

        tokenizeLine(line);
    }
    
    return 0;
}

void tokenizeLine(char *line) {
    Token tokens[MAX_TOKENS];
    int tokenCount = 0;

    paranoidLog("Tokenizing line...");
    
    char *token = strtok(line, " \n");
    while (token != NULL) {
        if (tokenCount < MAX_TOKENS) {
            strcpy(tokens[tokenCount].value, token);
            tokens[tokenCount].type = determineTokenType(token);
            tokenCount++;
        } else {
            paranoidLog("Warning: Maximum token limit reached.");
            break;
        }
        token = strtok(NULL, " \n");
    }

    printTokens(tokens, tokenCount);
}

void printTokens(Token tokens[], int tokenCount) {
    paranoidLog("Printing tokens...");
    
    for (int i = 0; i < tokenCount; i++) {
        printf("Token: %-20s Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD:
                printf("Keyword\n");
                break;
            case TOKEN_IDENTIFIER:
                printf("Identifier\n");
                break;
            case TOKEN_NUMBER:
                printf("Number\n");
                break;
            case TOKEN_SYMBOL:
                printf("Symbol\n");
                break;
            case TOKEN_STRING:
                printf("String\n");
                break;
            default:
                printf("Unknown\n");
                break;
        }
    }
}

TokenType determineTokenType(char *value) {
    // List of C keywords (partial for brevity)
    const char *keywords[] = {
        "int", "float", "double", "char", "return",
        "if", "else", "while", "for", "break",
        "continue", "void", "struct", "typedef", "static",
        "extern", "const", "volatile", "unsigned", "signed"
    };
    size_t keywordCount = sizeof(keywords) / sizeof(keywords[0]);

    // Check if the value is a keyword
    for (size_t i = 0; i < keywordCount; i++) {
        if (strcmp(value, keywords[i]) == 0) {
            return TOKEN_KEYWORD;
        }
    }

    // Check if the value is a number
    char *endptr;
    strtol(value, &endptr, 10);
    if (*endptr == '\0') {
        return TOKEN_NUMBER;
    }

    // Check if the value is a string (simple check for quotes)
    if (value[0] == '\"' && value[strlen(value) - 1] == '\"') {
        return TOKEN_STRING;
    }
    
    // Check if the value contains only valid characters (C identifiers)
    if ((isalpha(value[0]) || value[0] == '_') && !strpbrk(value, "!@#$%^&*()-+=~`|\\';:\"<>,?")) {
        return TOKEN_IDENTIFIER;
    }

    // Otherwise, it's a symbol or unknown
    if (strlen(value) == 1) {
        return TOKEN_SYMBOL;
    }

    return TOKEN_UNKNOWN;
}

void paranoidLog(const char *message) {
    printf("[LOG]: %s\n", message);
}