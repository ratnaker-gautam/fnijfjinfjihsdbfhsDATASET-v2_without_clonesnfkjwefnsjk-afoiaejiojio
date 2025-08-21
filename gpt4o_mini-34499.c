//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 256
#define MAX_TOKEN_LENGTH 64

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char *keywords[] = {
    "int", "float", "double", "char", "void", "if", "else", "for", "while", "return", "break", "continue"
};

int is_keyword(const char *token) {
    for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType identify_token(const char *token) {
    if (isdigit(token[0])) {
        return TOKEN_NUMBER;
    } else if (isalpha(token[0]) || token[0] == '_') {
        return is_keyword(token) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
    } else if (strchr("+-*/=<>!&|", token[0]) != NULL) {
        return TOKEN_OPERATOR;
    } else if (strchr("();{},.", token[0]) != NULL) {
        return TOKEN_PUNCTUATION;
    }
    return TOKEN_UNKNOWN;
}

void parse_line(const char *line) {
    char *token;
    Token tokens[MAX_TOKENS];
    int count = 0;

    char *line_copy = strdup(line); // Duplicate the line to avoid modifying original
    token = strtok(line_copy, " \t\n");

    while (token != NULL && count < MAX_TOKENS) {
        Token new_token;
        strncpy(new_token.value, token, MAX_TOKEN_LENGTH - 1);
        new_token.value[MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null termination
        new_token.type = identify_token(token);
        
        tokens[count++] = new_token;
        token = strtok(NULL, " \t\n");
    }

    // Print the tokens
    for (int i = 0; i < count; i++) {
        const char *type_str;
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER: type_str = "Identifier"; break;
            case TOKEN_NUMBER: type_str = "Number"; break;
            case TOKEN_OPERATOR: type_str = "Operator"; break;
            case TOKEN_PUNCTUATION: type_str = "Punctuation"; break;
            case TOKEN_KEYWORD: type_str = "Keyword"; break;
            default: type_str = "Unknown"; break;
        }
        printf("Token: %-20s Type: %s\n", tokens[i].value, type_str);
    }

    free(line_copy); // Free the duplicated string
}

void parse_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_file(argv[1]);
    return EXIT_SUCCESS;
}