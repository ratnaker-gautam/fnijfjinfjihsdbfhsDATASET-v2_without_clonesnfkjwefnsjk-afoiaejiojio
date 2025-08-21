//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *value;
    int length;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *value, int length) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        exit(1);
    }
    tokens[num_tokens].value = value;
    tokens[num_tokens].length = length;
    num_tokens++;
}

void tokenize(char *text) {
    char *word_start = text;
    int word_length = 0;
    bool in_word = false;

    while (*text!= '\0') {
        if (isalnum(*text)) {
            if (!in_word) {
                word_start = text;
                in_word = true;
            }
            word_length++;
        } else if (in_word) {
            add_token(word_start, word_length);
            in_word = false;
        }
        text++;
    }

    if (in_word) {
        add_token(word_start, word_length);
    }
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].value, tokens[i].length);
    }
}

int main() {
    char text[1000];
    printf("Enter a string to tokenize:\n");
    fgets(text, sizeof(text), stdin);
    tokenize(text);
    print_tokens();
    return 0;
}