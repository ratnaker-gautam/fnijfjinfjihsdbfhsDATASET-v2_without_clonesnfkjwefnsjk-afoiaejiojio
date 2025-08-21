//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char token[MAX_TOKEN_LENGTH];
    int line_number;
} Token;

// Function prototypes
void tokenize_line(char *line, Token *tokens, int *token_count, int line_number);
void display_tokens(Token *tokens, int token_count);
int is_keyword(const char *token);
int is_identifier(const char *token);
int is_operator(const char *token);
int is_number(const char *token);

const char *keywords[] = {
    "int", "float", "char", "return", "if", "else", "while", "for", "break", "continue", 
    "void", "struct", "typedef", "static", "const", "enum", "include", "define", NULL
};

int main() {
    FILE *file;
    char line[256];
    Token tokens[MAX_TOKENS];
    int token_count = 0;
    int line_number = 0;

    file = fopen("test.c", "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file.\n");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file)) {
        line_number++;
        tokenize_line(line, tokens, &token_count, line_number);
    }

    fclose(file);
    display_tokens(tokens, token_count);

    return EXIT_SUCCESS;
}

void tokenize_line(char *line, Token *tokens, int *token_count, int line_number) {
    char *token = strtok(line, " \n\t;,-(){}[]");
    while (token != NULL) {
        if (*token_count < MAX_TOKENS) {
            strcpy(tokens[*token_count].token, token);
            tokens[*token_count].line_number = line_number;

            if (is_keyword(token)) {
                printf("Keyword: %s found on line %d\n", token, line_number);
            } else if (is_identifier(token)) {
                printf("Identifier: %s found on line %d\n", token, line_number);
            } else if (is_operator(token)) {
                printf("Operator: %s found on line %d\n", token, line_number);
            } else if (is_number(token)) {
                printf("Number: %s found on line %d\n", token, line_number);
            } else {
                printf("Unknown: %s found on line %d\n", token, line_number);
            }
            (*token_count)++;
        } else {
            fprintf(stderr, "Error: Too many tokens!\n");
            break;
        }

        token = strtok(NULL, " \n\t;,-(){}[]");
    }
}

void display_tokens(Token *tokens, int token_count) {
    printf("\nTokens found:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Token: %s (Line: %d)\n", tokens[i].token, tokens[i].line_number);
    }
}

int is_keyword(const char *token) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_identifier(const char *token) {
    if (isalpha(token[0]) || token[0] == '_') {
        for (int i = 1; token[i] != '\0'; i++) {
            if (!isalnum(token[i]) && token[i] != '_') {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

int is_operator(const char *token) {
    return (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0 ||
            strcmp(token, "/") == 0 || strcmp(token, "==") == 0 || strcmp(token, "=") == 0 ||
            strcmp(token, "!=") == 0 || strcmp(token, ">") == 0 || strcmp(token, "<") == 0 ||
            strcmp(token, ">=") == 0 || strcmp(token, "<=") == 0 || strcmp(token, "++") == 0 ||
            strcmp(token, "--") == 0);
}

int is_number(const char *token) {
    for (int i = 0; token[i] != '\0'; i++) {
        if (!isdigit(token[i])) {
            return 0;
        }
    }
    return 1;
}