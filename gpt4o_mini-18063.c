//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_TOKENS 100

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int count;
} TokenList;

typedef struct {
    char *line;
    char *current_position;
} ParserState;

void init_token_list(TokenList *token_list) {
    token_list->count = 0;
}

int is_whitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

char *skip_whitespace(char *ptr) {
    while (is_whitespace(*ptr)) {
        ptr++;
    }
    return ptr;
}

void add_token(TokenList *token_list, const char *token) {
    if (token_list->count < MAX_TOKENS) {
        strncpy(token_list->tokens[token_list->count], token, MAX_TOKEN_LENGTH);
        token_list->tokens[token_list->count][MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null termination
        token_list->count++;
    } else {
        printf("Error: Maximum token limit reached.\n");
    }
}

void parse_line(ParserState *parser_state, TokenList *token_list) {
    char *start = parser_state->current_position;

    while (*start != '\0') {
        start = skip_whitespace(start);
        if (*start == '\0') {
            break; // End of line
        }

        char *end = start;
        while (*end != '\0' && !is_whitespace(*end) && *end != ';') {
            end++;
        }

        if (end > start) {
            char token[MAX_TOKEN_LENGTH];
            strncpy(token, start, end - start);
            token[end - start] = '\0'; // Null terminate the token
            add_token(token_list, token);
            start = end;
        }
        
        if (*end == ';') {
            break; // Break on statement end
        }
    }
}

void parse_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, sizeof(line), file)) {
        line_number++;
        
        ParserState parser_state = {line, line};
        TokenList token_list;
        init_token_list(&token_list);

        printf("Parsing line %d: \"%s\"\n", line_number, line);
        
        while (*parser_state.current_position != '\0') {
            parse_line(&parser_state, &token_list);
        }

        printf("Tokens extracted:\n");
        for (int i = 0; i < token_list.count; i++) {
            printf("  Token[%d]: %s\n", i, token_list.tokens[i]);
        }
        printf("\n");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    parse_file(filename);

    return EXIT_SUCCESS;
}