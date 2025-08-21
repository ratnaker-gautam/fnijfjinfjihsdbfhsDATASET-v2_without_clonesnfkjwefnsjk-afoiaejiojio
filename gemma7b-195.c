//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

typedef struct Token {
    char *name;
    char *value;
    struct Token *next;
} Token;

Token *extract_metadata(char *source) {
    Token *head = NULL;
    char *token_start = NULL;
    char *token_end = NULL;
    char *key_start = NULL;
    char *key_end = NULL;
    char key[MAX_TOKENS];
    char value[MAX_TOKENS];

    // Iterate over the source text to find tokens
    for (token_start = source; token_start && *token_start; token_start++) {
        // Skip comments and quoted strings
        if (*token_start == '/' || *token_start == '"') {
            continue;
        }

        // Identify the token and key-value pairs
        token_end = token_start;
        while (*token_end && !isspace(*token_end) && *token_end != '=') {
            token_end++;
        }

        key_start = token_end;
        key_end = key_start;
        while (*key_start && isspace(*key_start)) {
            key_start++;
        }

        key_end = key_start;
        while (*key_end && !isspace(*key_end) && *key_end != '=') {
            key_end++;
        }

        // Create a new token and add it to the list
        Token *new_token = malloc(sizeof(Token));
        new_token->name = strdup(key);
        new_token->value = strdup(value);
        new_token->next = head;
        head = new_token;
    }

    return head;
}

int main() {
    char source[] = "foo: 10, bar: 20, baz: 30";
    Token *tokens = extract_metadata(source);

    // Print the tokens
    for (Token *token = tokens; token; token = token->next) {
        printf("%s: %s\n", token->name, token->value);
    }

    return 0;
}