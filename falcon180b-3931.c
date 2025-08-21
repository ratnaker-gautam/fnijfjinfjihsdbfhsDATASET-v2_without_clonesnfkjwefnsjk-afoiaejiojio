//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

typedef struct {
    char *key;
    int value;
} Token;

int compare_tokens(const void *a, const void *b) {
    Token *token_a = (Token *)a;
    Token *token_b = (Token *)b;

    return strcmp(token_a->key, token_b->key);
}

void process_line(char *line, Token *tokens) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        Token *token = malloc(sizeof(Token));
        token->key = strdup(word);
        token->value = 1;

        int i;
        for (i = 0; i < tokens->value; i++) {
            if (strcmp(tokens[i].key, token->key) == 0) {
                tokens[i].value++;
                free(token->key);
                free(token);
                break;
            }
        }

        if (i == tokens->value) {
            tokens->value++;
            tokens = realloc(tokens, sizeof(Token) * tokens->value);
            tokens[tokens->value - 1] = *token;
        }

        word = strtok(NULL, " ");
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];

    file = fopen("logfile.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    int tokens_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(line, tokens);
        qsort(tokens, tokens_count, sizeof(Token), compare_tokens);
    }

    for (int i = 0; i < tokens_count; i++) {
        printf("%s: %d\n", tokens[i].key, tokens[i].value);
    }

    fclose(file);
    return 0;
}