//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define BUFFER 256

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    char value[BUFFER];
} Token;

static const char *keywords[] = {
    "if",
    "else",
    "while",
    "return",
    "int",
    "float",
    "void",
    NULL
};

int is_keyword(const char *token) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1; // Token is a keyword
        }
    }
    return 0; // Token is not a keyword
}

int is_operator(char c) {
    char operators[] = "+-*/=<>!";
    for (int i = 0; operators[i] != '\0'; i++) {
        if (c == operators[i]) {
            return 1; // Character is an operator
        }
    }
    return 0; // Character is not an operator
}

TokenType classify_token(const char *token) {
    if (is_keyword(token)) {
        return TOKEN_KEYWORD;
    } else if (sscanf(token, "%d", NULL) == 1) {
        return TOKEN_NUMBER;
    } else if (is_operator(token[0])) {
        return TOKEN_OPERATOR;
    } else if (strlen(token) > 0) {
        return TOKEN_IDENTIFIER;
    }
    return TOKEN_UNKNOWN;
}

void parse_line(const char *line) {
    char temp[BUFFER];
    int index = 0;
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    for (int i = 0; i <= strlen(line); i++) {
        if (line[i] == ' ' || line[i] == ';' || line[i] == '\0') {
            if (index > 0) {
                temp[index] = '\0';
                TokenType type = classify_token(temp);
                tokens[token_count].type = type;
                strcpy(tokens[token_count].value, temp);
                token_count++;
                index = 0; // Reset the index for the next token
            }
        } else {
            temp[index++] = line[i];
        }
    }

    // Print parsed tokens
    for (int i = 0; i < token_count; i++) {
        printf("Token %d: Type = %d, Value = '%s'\n", i + 1, tokens[i].type, tokens[i].value);
    }
}

void parse_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return;
    }

    char line[BUFFER];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    printf("Sherlock's C Syntax Parser is now analyzing the file: %s\n", argv[1]);
    parse_file(argv[1]);

    return 0;
}