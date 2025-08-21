//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 64
#define MAX_NUM_TOKENS 128

typedef struct {
    char *tokens[MAX_NUM_TOKENS];
    int token_count;
} TokenList;

void init_token_list(TokenList *list) {
    for (int i = 0; i < MAX_NUM_TOKENS; i++) {
        list->tokens[i] = (char *)malloc(MAX_TOKEN_LENGTH * sizeof(char));
    }
    list->token_count = 0;
}

void free_token_list(TokenList *list) {
    for (int i = 0; i < MAX_NUM_TOKENS; i++) {
        free(list->tokens[i]);
    }
}

void tokenize_line(const char *line, TokenList *list) {
    char *token = strtok((char *)line, " \t\n");
    list->token_count = 0;

    while (token != NULL && list->token_count < MAX_NUM_TOKENS) {
        strncpy(list->tokens[list->token_count++], token, MAX_TOKEN_LENGTH - 1);
        list->tokens[list->token_count - 1][MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null-termination
        token = strtok(NULL, " \t\n");
    }
}

void print_tokens(const TokenList *list) {
    printf("Tokens:\n");
    for (int i = 0; i < list->token_count; i++) {
        printf("Token[%d]: %s\n", i, list->tokens[i]);
    }
}

int is_keyword(const char *token) {
    const char *keywords[] = {
        "int", "float", "double", "char", "if", "else", "while", "return", "void", "for", NULL
    };

    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void highlight_keywords(const TokenList *list) {
    printf("Highlighted Keywords:\n");
    for (int i = 0; i < list->token_count; i++) {
        if (is_keyword(list->tokens[i])) {
            printf("\033[1;32m%s\033[0m\n", list->tokens[i]); // Green color
        } else {
            printf("%s\n", list->tokens[i]);
        }
    }
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    TokenList token_list;
    init_token_list(&token_list);
    
    while (fgets(line, sizeof(line), file)) {
        tokenize_line(line, &token_list);
        print_tokens(&token_list);
        highlight_keywords(&token_list);
    }

    fclose(file);
    free_token_list(&token_list);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);
    return EXIT_SUCCESS;
}