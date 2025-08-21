//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1024

typedef struct Token {
    char *word;
    struct Token *next;
} Token;

Token *extract_metadata(char *text) {
    char *token_stream[MAX_TOKENS];
    Token *tokens = NULL;
    int token_index = 0;

    // Tokenize the text
    token_stream[token_index++] = strtok(text, ":");
    while (token_stream[token_index] != NULL) {
        token_stream[token_index++] = strtok(NULL, ":");
    }

    // Create a linked list of tokens
    for (int i = 0; token_stream[i] != NULL; i++) {
        tokens = malloc(sizeof(Token));
        tokens->word = strdup(token_stream[i]);
        tokens->next = NULL;

        if (tokens == NULL) {
            printf("Error allocating memory for token.\n");
            return NULL;
        }

        if (tokens != NULL) {
            tokens->next = tokens;
        }
    }

    return tokens;
}

int main() {
    char *text = "Name: John Doe\nAge: 30\nEmail: john.doe@example.com";
    Token *tokens = extract_metadata(text);

    // Print the tokens
    for (Token *token = tokens; token; token = token->next) {
        printf("%s: %s\n", token->word, token->word);
    }

    return 0;
}