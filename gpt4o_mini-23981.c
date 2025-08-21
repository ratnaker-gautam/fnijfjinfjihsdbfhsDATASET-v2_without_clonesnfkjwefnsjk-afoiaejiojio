//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 64
#define MAX_LINE_LENGTH 256

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_SYMBOL,
    TOKEN_STRING,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

const char *keywords[] = {
    "int", "float", "char", "void", "return", "if", "else", "while", "for", "continue", "break"
};
const int num_keywords = sizeof(keywords) / sizeof(keywords[0]);

int is_keyword(const char *str) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void add_token(Token *tokens, int *token_count, TokenType type, const char *value) {
    if (*token_count < MAX_TOKENS) {
        tokens[*token_count].type = type;
        strncpy(tokens[*token_count].value, value, MAX_TOKEN_LENGTH);
        tokens[*token_count].value[MAX_TOKEN_LENGTH - 1] = '\0'; // ensure null-termination
        (*token_count)++;
    } else {
        printf("Token limit exceeded!\n");
    }
}

void tokenize_line(const char *line, Token *tokens, int *token_count) {
    char buffer[MAX_TOKEN_LENGTH];
    int buffer_index = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isspace(line[i])) {
            if (buffer_index > 0) {
                buffer[buffer_index] = '\0';
                if (is_keyword(buffer)) {
                    add_token(tokens, token_count, TOKEN_KEYWORD, buffer);
                } else if (isdigit(buffer[0])) {
                    add_token(tokens, token_count, TOKEN_NUMBER, buffer);
                } else if (buffer[0] != '\0') {
                    add_token(tokens, token_count, TOKEN_IDENTIFIER, buffer);
                }
                buffer_index = 0; // reset buffer
            }
        } else if (line[i] == '\"') {
            // Handle string literals
            int start = i + 1;
            while (line[++i] != '\"' && line[i] != '\0'); // find closing quote
            strncpy(buffer, line + start, i - start);
            buffer[i - start] = '\0';
            add_token(tokens, token_count, TOKEN_STRING, buffer);
        } else if (ispunct(line[i])) {
            // Handle punctuation
            buffer[0] = line[i];
            buffer[1] = '\0';
            add_token(tokens, token_count, TOKEN_SYMBOL, buffer);
        } else {
            // Continue building identifier or number
            buffer[buffer_index++] = line[i];
        }
    }
    // Handle last token in line
    if (buffer_index > 0) {
        buffer[buffer_index] = '\0';
        if (is_keyword(buffer)) {
            add_token(tokens, token_count, TOKEN_KEYWORD, buffer);
        } else if (isdigit(buffer[0])) {
            add_token(tokens, token_count, TOKEN_NUMBER, buffer);
        } else if (buffer[0] != '\0') {
            add_token(tokens, token_count, TOKEN_IDENTIFIER, buffer);
        }
    }
}

void print_tokens(Token *tokens, int token_count) {
    for (int i = 0; i < token_count; i++) {
        printf("Token: Type=%d, Value=%s\n", tokens[i].type, tokens[i].value);
    }
}

int main() {
    FILE *file = fopen("source.c", "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        tokenize_line(line, tokens, &token_count);
    }

    fclose(file);

    print_tokens(tokens, token_count);
    return EXIT_SUCCESS;
}