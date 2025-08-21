//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_TOKENS 64

typedef struct {
    char *tokens[MAX_TOKENS];
    int token_count;
} TokenList;

void initialize_token_list(TokenList *list) {
    list->token_count = 0;
    for (int i = 0; i < MAX_TOKENS; i++) {
        list->tokens[i] = NULL;
    }
}

void free_token_list(TokenList *list) {
    for (int i = 0; i < list->token_count; i++) {
        free(list->tokens[i]);
    }
}

void tokenize_line(const char *line, TokenList *token_list) {
    char *line_copy = strdup(line);
    char *token = strtok(line_copy, " \t\n");
    
    while (token != NULL && token_list->token_count < MAX_TOKENS) {
        token_list->tokens[token_list->token_count++] = strdup(token);
        token = strtok(NULL, " \t\n");
    }
    
    free(line_copy);
}

void print_tokens(TokenList *list) {
    printf("Tokens:\n");
    for (int i = 0; i < list->token_count; i++) {
        printf("%s\n", list->tokens[i]);
    }
}

int is_variable_declaration(const char *line) {
    // Simple check for variable declaration
    return (strstr(line, "int ") || strstr(line, "float ") || 
            strstr(line, "char ") || strstr(line, "double "));
}

void parse_line(const char *line) {
    TokenList token_list;
    initialize_token_list(&token_list);
    
    tokenize_line(line, &token_list);
    
    if (is_variable_declaration(line)) {
        printf("Variable Declaration Found:\n");
    } else {
        printf("Not a Variable Declaration:\n");
    }

    print_tokens(&token_list);
    
    free_token_list(&token_list);
}

void parse_source_code(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source_file.c>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_source_code(argv[1]);

    return EXIT_SUCCESS;
}