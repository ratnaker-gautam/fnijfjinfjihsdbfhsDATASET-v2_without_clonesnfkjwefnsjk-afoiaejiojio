//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024
#define MAX_TOKENS 100

typedef struct {
    char *tokens[MAX_TOKENS];
    int count;
} TokenList;

typedef struct {
    char *source_code;
    int line_number;
} SourceCode;

void init_token_list(TokenList *list) {
    list->count = 0;
    for (int i = 0; i < MAX_TOKENS; i++) {
        list->tokens[i] = NULL;
    }
}

void free_token_list(TokenList *list) {
    for (int i = 0; i < list->count; i++) {
        free(list->tokens[i]);
    }
}

int is_whitespace(char c) {
    return isspace(c);
}

int is_identifier_char(char c) {
    return isalnum(c) || c == '_';
}

void tokenize_line(SourceCode *source, TokenList *tokens, char *line) {
    char *token = strtok(line, " \t\n");
    while (token != NULL && tokens->count < MAX_TOKENS) {
        tokens->tokens[tokens->count] = strdup(token);
        tokens->count++;
        token = strtok(NULL, " \t\n");
    }
}

void parse_source_code(SourceCode *source) {
    char *line = strtok(source->source_code, "\n");
    TokenList token_list;
    init_token_list(&token_list);

    while (line != NULL) {
        printf("Line %d: %s\n", source->line_number, line);
        tokenize_line(source, &token_list, line);
        for (int i = 0; i < token_list.count; i++) {
            printf("Token[%d]: %s\n", i, token_list.tokens[i]);
        }
        free_token_list(&token_list);
        token_list.count = 0; 
        source->line_number++;
        line = strtok(NULL, "\n");
    }
}


char *read_source_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return NULL;
    }

    char *buffer = malloc(MAX_BUFFER);
    if (!buffer) {
        perror("Failed to allocate memory");
        fclose(file);
        return NULL;
    }

    size_t total_length = 0;
    while (fgets(buffer + total_length, MAX_BUFFER - total_length, file) != NULL) {
        total_length += strlen(buffer + total_length);
        if (total_length >= MAX_BUFFER - 1) {
            break; 
        }
    }
    fclose(file);
    return buffer;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source_file.c>\n", argv[0]);
        return EXIT_FAILURE;
    }

    SourceCode source;
    source.source_code = read_source_file(argv[1]);
    if (source.source_code == NULL) {
        return EXIT_FAILURE;
    }
    
    source.line_number = 1;
    parse_source_code(&source);

    free(source.source_code);
    return EXIT_SUCCESS;
}