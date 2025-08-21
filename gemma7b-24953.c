//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TOKENS 1024

typedef struct Token {
    char* name;
    char* value;
    struct Token* next;
} Token;

Token* extract_metadata(char* text) {
    Token* head = NULL;
    char* token_start = text;
    char* token_end = NULL;

    while (token_start) {
        token_end = strstr(token_start, ":");
        if (token_end) {
            char* token_name = malloc(token_end - token_start);
            memcpy(token_name, token_start, token_end - token_start);
            token_name[token_end - token_start] = '\0';

            char* token_value = malloc(1);
            *token_value = '\0';

            Token* new_token = malloc(sizeof(Token));
            new_token->name = token_name;
            new_token->value = token_value;
            new_token->next = head;
            head = new_token;
        }

        token_start = token_end + 1;
    }

    return head;
}

int main() {
    char* text = "This is a document with some metadata: name=John Doe, age=30, city=New York";

    Token* metadata = extract_metadata(text);

    while (metadata) {
        printf("Name: %s, Value: %s\n", metadata->name, metadata->value);
        metadata = metadata->next;
    }

    return 0;
}