//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int len;
} Token;

Token tokens[MAX_TOKENS];
int numTokens = 0;

void addToken(char *str) {
    if (numTokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[numTokens].token = strdup(str);
    tokens[numTokens].len = strlen(str);
    numTokens++;
}

void printTokens() {
    for (int i = 0; i < numTokens; i++) {
        printf("%s (%d)\n", tokens[i].token, tokens[i].len);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    char line[MAX_TOKEN_LEN];
    while (fgets(line, MAX_TOKEN_LEN, file)!= NULL) {
        int len = strlen(line);
        for (int i = 0; i < len; i++) {
            if (isalpha(line[i])) {
                char word[MAX_TOKEN_LEN];
                int wordLen = 0;
                while (isalpha(line[i])) {
                    strncat(word, &line[i], 1);
                    i++;
                    wordLen++;
                }
                addToken(word);
            }
        }
    }

    fclose(file);
    printTokens();

    return 0;
}