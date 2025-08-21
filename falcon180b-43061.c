//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *value;
    int length;
} Token;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_TOKEN_LENGTH];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_TOKEN_LENGTH, fp)!= NULL) {
        char *token;
        int i = 0;

        token = strtok(line, " ");
        while (token!= NULL && i < MAX_TOKENS) {
            tokens[i].value = token;
            tokens[i].length = strlen(token);
            i++;
            token = strtok(NULL, " ");
        }
        num_tokens = i;
    }

    fclose(fp);

    // Print out the tokens
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].value, tokens[i].length);
    }

    return 0;
}