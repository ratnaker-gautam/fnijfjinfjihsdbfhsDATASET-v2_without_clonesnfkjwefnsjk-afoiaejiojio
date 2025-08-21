//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *token;
    int count;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *token) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].token = strdup(token);
    tokens[num_tokens].count = 1;
    num_tokens++;
}

int is_spam(char *text) {
    int i, j, k, n;
    char word[MAX_TOKEN_LENGTH];
    int word_count = 0;
    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            word[0] = tolower(text[i]);
            word_count = 1;
            for (j = i + 1; j < strlen(text); j++) {
                if (isalpha(text[j])) {
                    strcat(word, tolower(text[j]));
                    word_count++;
                } else {
                    break;
                }
            }
            for (k = 0; k < num_tokens; k++) {
                n = strlen(tokens[k].token);
                if (strncmp(word, tokens[k].token, n) == 0 && word_count == n) {
                    tokens[k].count++;
                }
            }
        }
    }
    int spam_count = 0;
    for (i = 0; i < num_tokens; i++) {
        if (tokens[i].count >= 3) {
            spam_count++;
        }
    }
    return spam_count > 0? 1 : 0;
}

int main() {
    char text[MAX_TOKEN_LENGTH];
    printf("Enter text to analyze:\n");
    fgets(text, MAX_TOKEN_LENGTH, stdin);
    int is_spam_result = is_spam(text);
    if (is_spam_result) {
        printf("Text is spam\n");
    } else {
        printf("Text is not spam\n");
    }
    return 0;
}