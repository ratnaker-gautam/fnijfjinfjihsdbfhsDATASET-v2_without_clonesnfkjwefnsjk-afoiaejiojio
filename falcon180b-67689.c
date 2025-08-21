//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char *word;
    int count;
} Token;

void tokenize(char *text, Token *tokens) {
    char *word = strtok(text, ",.?!;");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_TOKENS && tokens[i].word!= NULL; i++) {
            if (strcmp(tokens[i].word, word) == 0) {
                tokens[i].count++;
                break;
            }
        }
        if (i == MAX_TOKENS) {
            printf("Error: token table full\n");
            exit(1);
        }
        Token new_token;
        strncpy(new_token.word, word, MAX_TOKEN_LENGTH);
        new_token.word[MAX_TOKEN_LENGTH - 1] = '\0';
        new_token.count = 1;
        tokens[i] = new_token;
        word = strtok(NULL, ",.?!;");
    }
}

int is_spam(Token *tokens) {
    int total_tokens = 0;
    int spam_tokens = 0;
    int i;
    for (i = 0; i < MAX_TOKENS && tokens[i].word!= NULL; i++) {
        total_tokens++;
        if (tokens[i].count > 1) {
            spam_tokens++;
        }
    }
    if (spam_tokens > total_tokens / 2) {
        return 1;
    }
    return 0;
}

int main() {
    char input[1000];
    Token tokens[MAX_TOKENS];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        tokenize(input, tokens);
        if (is_spam(tokens)) {
            printf("Spam detected\n");
        } else {
            printf("No spam detected\n");
        }
    }
    return 0;
}