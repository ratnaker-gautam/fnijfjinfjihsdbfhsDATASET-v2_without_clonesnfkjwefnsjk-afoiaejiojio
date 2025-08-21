//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKENS 50
#define MAX_TOKEN_LEN 20

typedef struct {
    char *token;
    int freq;
} Token;

void tokenize(char *text, Token *tokens) {
    char *p = strtok(text, " ");
    int i = 0;

    while (p!= NULL) {
        if (i >= MAX_TOKENS) {
            break;
        }
        tokens[i].token = p;
        i++;
        p = strtok(NULL, " ");
    }
}

void count_tokens(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        tokens[i].freq = 0;
    }
}

void train(char *filename, Token *tokens) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[MAX_TOKEN_LEN];
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        tokenize(line, tokens);
    }

    fclose(fp);
}

void classify(char *text, Token *tokens) {
    tokenize(text, tokens);
    int spam_score = 0;

    for (int i = 0; i < MAX_TOKENS; i++) {
        if (tokens[i].freq > 0) {
            spam_score += tokens[i].freq;
        }
    }

    if (spam_score > 0) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }
}

int main() {
    Token tokens[MAX_TOKENS];
    train("training_data.txt", tokens);
    char text[] = "Make money fast from home";
    classify(text, tokens);
    return 0;
}