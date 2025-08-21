//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *word;
    int count;
} Token;

void tokenize(char *message, Token *tokens) {
    char *word = strtok(message, ",.!?;:");
    int i = 0;

    while (word!= NULL) {
        if (i >= MAX_TOKENS) {
            break;
        }

        if (strlen(word) > MAX_TOKEN_LENGTH) {
            word = strtok(NULL, ",.!?;:");
            continue;
        }

        tokens[i].word = strdup(word);
        tokens[i].count = 1;
        i++;

        word = strtok(NULL, ",.!?;:");
    }
}

void count_tokens(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        tokens[i].count = 0;
    }
}

int is_spam(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        if (tokens[i].count > 0) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char message[1000];
    Token tokens[MAX_TOKENS];

    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    tokenize(message, tokens);
    count_tokens(tokens, MAX_TOKENS);

    if (is_spam(tokens, MAX_TOKENS)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}