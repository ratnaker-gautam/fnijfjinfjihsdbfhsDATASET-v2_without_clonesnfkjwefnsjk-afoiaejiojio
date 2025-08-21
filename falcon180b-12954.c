//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100
#define SPAM_THRESHOLD 0.75

typedef struct {
    char *word;
    int count;
} Token;

void tokenize(char *text, Token *tokens) {
    char *word = strtok(text, ",.?!;:");
    int i = 0;
    while (word!= NULL) {
        if (i >= MAX_TOKENS) {
            break;
        }
        if (strlen(word) > MAX_TOKEN_LEN) {
            word = strtok(NULL, ",.?!;:");
            continue;
        }
        tokens[i].word = strdup(word);
        tokens[i].count = 1;
        i++;
        word = strtok(NULL, ",.?!;:");
    }
}

void count_tokens(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        tokens[i].count++;
    }
}

int get_spam_score(Token *tokens, int num_tokens) {
    int spam_score = 0;
    for (int i = 0; i < num_tokens; i++) {
        if (tokens[i].count > 1) {
            spam_score += tokens[i].count;
        }
    }
    return (float)spam_score / num_tokens;
}

int main() {
    FILE *input_file;
    char input_text[100000];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    fread(input_text, sizeof(char), 100000, input_file);
    fclose(input_file);

    tokenize(input_text, tokens);
    count_tokens(tokens, num_tokens);

    float spam_score = get_spam_score(tokens, num_tokens);

    if (spam_score >= SPAM_THRESHOLD) {
        printf("Input is likely spam.\n");
    } else {
        printf("Input is not spam.\n");
    }

    return 0;
}