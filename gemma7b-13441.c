//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1024

typedef struct Token {
    char *name;
    int value;
    struct Token *next;
} Token;

Token *extract_metadata(char *source) {
    char *p, *q, *r, token[MAX_TOKENS];
    Token *head = NULL;
    int i = 0;

    p = source;
    while (*p) {
        q = strchr(p, ':');
        if (q) {
            r = strchr(q, ';');
            if (r) {
                token[i++] = strdup(q + 1);
                token[i++] = '\0';
                head = token_add(head, token);
            }
        }
        p++;
    }

    return head;
}

void token_add(Token *head, char *token) {
    Token *new_token = malloc(sizeof(Token));
    new_token->name = strdup(token);
    new_token->value = 0;
    new_token->next = NULL;

    if (head) {
        head->next = new_token;
    } else {
        head = new_token;
    }

    return head;
}

int main() {
    char *source = "name: John Doe\n"
                     "age: 30\n"
                     "occupation: Software Engineer\n";

    Token *head = extract_metadata(source);

    while (head) {
        printf("%s: %d\n", head->name, head->value);
        head = head->next;
    }

    return 0;
}