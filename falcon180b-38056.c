//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKENS 100
#define MAX_KEYWORDS 20
#define MAX_KEYWORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 200

typedef struct {
    char *keyword;
    int keyword_length;
    int token_index;
} Keyword;

typedef struct {
    char *word;
    int length;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens;

Keyword keywords[MAX_KEYWORDS];
int num_keywords;

char sentence[MAX_SENTENCE_LENGTH];

void init_keywords() {
    keywords[0].keyword = "programming";
    keywords[0].keyword_length = strlen(keywords[0].keyword);
    keywords[0].token_index = 0;

    num_keywords = 1;
}

void tokenize(char *sentence) {
    int i, j;
    char *token;

    num_tokens = 0;
    token = strtok(sentence, " ");

    while (token!= NULL) {
        if (num_tokens >= MAX_TOKENS) {
            printf("Error: Too many tokens\n");
            exit(1);
        }

        tokens[num_tokens].word = malloc(strlen(token) + 1);
        strcpy(tokens[num_tokens].word, token);
        tokens[num_tokens].length = strlen(tokens[num_tokens].word);

        num_tokens++;

        token = strtok(NULL, " ");
    }
}

void match_keywords() {
    int i, j;

    for (i = 0; i < num_keywords; i++) {
        for (j = 0; j < num_tokens; j++) {
            if (strcasecmp(keywords[i].keyword, tokens[j].word) == 0) {
                keywords[i].token_index = j;
                break;
            }
        }
    }
}

void print_keywords() {
    int i;

    for (i = 0; i < num_keywords; i++) {
        printf("Keyword %s found at index %d\n", keywords[i].keyword, keywords[i].token_index);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    init_keywords();
    tokenize(sentence);
    match_keywords();
    print_keywords();

    return 0;
}