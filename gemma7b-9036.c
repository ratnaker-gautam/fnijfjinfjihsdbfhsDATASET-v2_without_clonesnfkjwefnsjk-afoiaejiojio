//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1024

typedef struct Token {
    char *name;
    int line_number;
    struct Token *next;
} Token;

Token *extract_metadata(char *source_code) {
    Token *head = NULL;
    char *token_stream[MAX_TOKENS];
    char **tokens = token_stream;
    int token_count = 0;

    // Tokenize the source code
    char *p = source_code;
    while (p) {
        char *start = p;
        while (*p && !isspace(*p) && *p) {
            p++;
        }
        *tokens++ = start;
        token_count++;
    }

    // Create a linked list of tokens
    for (int i = 0; i < token_count; i++) {
        Token *new_token = malloc(sizeof(Token));
        new_token->name = strdup(*tokens);
        new_token->line_number = i + 1;
        new_token->next = head;
        head = new_token;
    }

    return head;
}

int main() {
    char source_code[] = "int main() {\n\n    printf(\"Hello, world!\");\n\n}";

    Token *tokens = extract_metadata(source_code);

    for (Token *token = tokens; token; token = token->next) {
        printf("Token: %s, Line Number: %d\n", token->name, token->line_number);
    }

    return 0;
}