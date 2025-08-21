//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *value;
    int length;
} Token;

int main() {
    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    char line[1000];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    while (fgets(line, 1000, fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens\n");
                return 1;
            }

            Token t;
            t.value = token;
            t.length = strlen(token);

            tokens[num_tokens++] = t;

            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    // Print out the tokens
    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s\n", i, tokens[i].value);
    }

    return 0;
}