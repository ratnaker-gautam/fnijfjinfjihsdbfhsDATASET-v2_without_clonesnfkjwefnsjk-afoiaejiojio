//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char* token;
    int length;
} token_t;

typedef struct {
    int count;
    token_t tokens[MAX_TOKENS];
} sentence_t;

void tokenize(char* sentence, sentence_t* result) {
    char* token = strtok(sentence, ",.!?;:");
    while (token!= NULL) {
        if (result->count >= MAX_TOKENS) {
            printf("Error: Too many tokens in sentence.\n");
            exit(1);
        }
        if (strlen(token) >= MAX_TOKEN_LENGTH) {
            printf("Error: Token is too long.\n");
            exit(1);
        }
        result->tokens[result->count].token = malloc(strlen(token) + 1);
        result->tokens[result->count].length = strlen(token);
        strcpy(result->tokens[result->count].token, token);
        result->count++;
        token = strtok(NULL, ",.!?;:");
    }
}

void print_tokens(sentence_t* result) {
    for (int i = 0; i < result->count; i++) {
        printf("%s (%d)\n", result->tokens[i].token, result->tokens[i].length);
    }
}

int main() {
    char* sentence = "The quick brown fox jumps over the lazy dog.";
    sentence_t result;
    tokenize(sentence, &result);
    print_tokens(&result);
    return 0;
}