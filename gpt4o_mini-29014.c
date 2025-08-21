//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_LINE_LENGTH 256

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char* keywords[] = {
    "int", "float", "double", "char", "if", "else", "while", "for", "return", "void", 
    "break", "continue", "switch", "case", "default", "struct", "enum", "typedef", 
    "static", "extern", "const", "sizeof", "volatile", "register", "goto", "inline"
};

#define NUM_KEYWORDS (sizeof(keywords) / sizeof(keywords[0]))

void tokenize_line(const char* line, Token* tokens, int* token_count) {
    const char* ptr = line;
    while (*ptr) {
        while (isspace(*ptr)) ptr++; 

        if (isalpha(*ptr) || (*ptr == '_')) {
            char identifier[MAX_TOKEN_LENGTH];
            int len = 0;
            while (isalnum(*ptr) || (*ptr == '_')) {
                identifier[len++] = *ptr++;
            }
            identifier[len] = '\0';
            TokenType type = TOKEN_IDENTIFIER;

            for (int i = 0; i < NUM_KEYWORDS; i++) {
                if (strcmp(identifier, keywords[i]) == 0) {
                    type = TOKEN_KEYWORD;
                    break;
                }
            }

            strcpy(tokens[*token_count].value, identifier);
            tokens[*token_count].type = type;
            (*token_count)++;
            continue;
        }

        if (isdigit(*ptr)) {
            char number[MAX_TOKEN_LENGTH];
            int len = 0;
            while (isdigit(*ptr)) {
                number[len++] = *ptr++;
            }
            number[len] = '\0';

            strcpy(tokens[*token_count].value, number);
            tokens[*token_count].type = TOKEN_NUMBER;
            (*token_count)++;
            continue;
        }

        if (ispunct(*ptr)) {
            char punct[MAX_TOKEN_LENGTH];
            int len = 0;
            punct[len++] = *ptr++;
            punct[len] = '\0';

            if (strchr("+-*/%=&|!<>?", punct[0]) != NULL) {
                strcpy(tokens[*token_count].value, punct);
                tokens[*token_count].type = TOKEN_OPERATOR;
            } else {
                strcpy(tokens[*token_count].value, punct);
                tokens[*token_count].type = TOKEN_PUNCTUATION;
            }
            (*token_count)++;
            continue;
        }

        ptr++;
    }
}

void print_tokens(Token* tokens, int token_count) {
    for (int i = 0; i < token_count; i++) {
        const char* type_str;

        switch (tokens[i].type) {
            case TOKEN_KEYWORD: type_str = "Keyword"; break;
            case TOKEN_IDENTIFIER: type_str = "Identifier"; break;
            case TOKEN_NUMBER: type_str = "Number"; break;
            case TOKEN_OPERATOR: type_str = "Operator"; break;
            case TOKEN_PUNCTUATION: type_str = "Punctuation"; break;
            default: type_str = "Unknown"; break;
        }

        printf("%s: %s\n", type_str, tokens[i].value);
    }
}

void parse_c_code(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_LINE_LENGTH];
    int token_count;

    while (fgets(line, sizeof(line), file)) {
        token_count = 0;
        tokenize_line(line, tokens, &token_count);
        print_tokens(tokens, token_count);
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source_file.c>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_c_code(argv[1]);

    return EXIT_SUCCESS;
}