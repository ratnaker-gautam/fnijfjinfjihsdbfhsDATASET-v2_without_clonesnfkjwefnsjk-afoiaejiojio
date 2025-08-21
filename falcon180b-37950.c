//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int freq;
} TokenFrequency;

TokenFrequency *tokens = NULL;
int numTokens = 0;

void init_tokens() {
    tokens = (TokenFrequency *)malloc(MAX_TOKENS * sizeof(TokenFrequency));
    numTokens = 0;
}

void add_token(char *token) {
    TokenFrequency *tf = tokens + numTokens;
    strcpy(tf->token, token);
    tf->freq = 1;
    numTokens++;
}

void print_tokens() {
    for (int i = 0; i < numTokens; i++) {
        printf("%s %d\n", tokens[i].token, tokens[i].freq);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", argv[1]);
        exit(1);
    }

    char line[MAX_TOKEN_LEN];
    char *token;
    init_tokens();

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(line, " \t\n\r\f,.?!:;\"'");
        while (token!= NULL) {
            add_token(token);
            token = strtok(NULL, " \t\n\r\f,.?!:;\"'");
        }
    }

    fclose(fp);

    print_tokens();

    return 0;
}