//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_WORD_LENGTH 50

struct token {
    char *word;
    int count;
};

struct token tokens[MAX_TOKENS];

int num_tokens = 0;

void add_token(char *word) {
    int i;
    for (i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i].word, word) == 0) {
            tokens[i].count++;
            return;
        }
    }
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    strcpy(tokens[num_tokens].word, word);
    tokens[num_tokens].count = 1;
    num_tokens++;
}

void print_tokens() {
    int i;
    for (i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].word, tokens[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    char *delim = ",.?!;:";

    printf("Enter a sentence:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    word = strtok(input, delim);
    while (word!= NULL) {
        add_token(word);
        word = strtok(NULL, delim);
    }

    print_tokens();

    return 0;
}