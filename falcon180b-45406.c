//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50
#define MIN_WORD_LEN 3

struct token {
    char word[MAX_TOKEN_LEN];
    int count;
};

struct token tokens[MAX_TOKENS];
int num_tokens = 0;

char* get_word(char* str) {
    char* word = strtok(str, " \t\n\r\f\v,.?!;:");
    while (word!= NULL && strlen(word) < MIN_WORD_LEN) {
        word = strtok(NULL, " \t\n\r\f\v,.?!;:");
    }
    return word;
}

void add_token(char* word) {
    int i;
    for (i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i].word, word) == 0) {
            tokens[i].count++;
            return;
        }
    }
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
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
    char line[1000];
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char* word = get_word(line);
        while (word!= NULL) {
            add_token(word);
            word = get_word(NULL);
        }
    }
    print_tokens();
    return 0;
}