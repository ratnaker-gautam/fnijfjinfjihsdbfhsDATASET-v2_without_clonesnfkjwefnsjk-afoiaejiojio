//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_NUM_TOKENS 100

typedef struct {
    char *value;
    int length;
} Token;

Token tokens[MAX_NUM_TOKENS];
int num_tokens = 0;

void add_token(char *value, int length) {
    if (num_tokens >= MAX_NUM_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    tokens[num_tokens].value = value;
    tokens[num_tokens].length = length;
    num_tokens++;
}

char *get_token_value(int index) {
    if (index < 0 || index >= num_tokens) {
        return NULL;
    }
    return tokens[index].value;
}

int get_token_length(int index) {
    if (index < 0 || index >= num_tokens) {
        return 0;
    }
    return tokens[index].length;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].value, tokens[i].length);
    }
}

int main() {
    char input[MAX_TOKEN_LENGTH];
    char *keyword = "cat";
    char *replacement = "dog";
    int keyword_length = strlen(keyword);
    int replacement_length = strlen(replacement);
    int input_length = 0;
    int i = 0;

    printf("Enter text to translate:\n");
    fgets(input, MAX_TOKEN_LENGTH, stdin);
    input_length = strlen(input);

    while (i < input_length) {
        int j = 0;
        while (j < keyword_length && input[i + j] == keyword[j]) {
            j++;
        }
        if (j == keyword_length) {
            add_token(replacement, replacement_length);
            i += keyword_length - 1;
        } else {
            add_token(&input[i], 1);
            i++;
        }
    }

    print_tokens();

    return 0;
}