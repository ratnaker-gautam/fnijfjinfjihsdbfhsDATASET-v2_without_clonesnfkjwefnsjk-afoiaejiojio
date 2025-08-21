//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char* token;
    int length;
} Token;

int main() {
    FILE* fp;
    char line[1000];
    char* resume;
    int numTokens = 0;
    Token tokens[MAX_TOKENS];

    if ((fp = fopen("resume.txt", "r")) == NULL) {
        printf("Error: Unable to open resume file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        resume = strdup(line);
        numTokens = parseResume(resume, tokens);
        free(resume);
    }

    fclose(fp);

    printf("Number of tokens: %d\n", numTokens);

    for (int i = 0; i < numTokens; i++) {
        printf("Token %d: %.*s\n", i, tokens[i].length, tokens[i].token);
    }

    return 0;
}

int parseResume(char* resume, Token tokens[MAX_TOKENS]) {
    int numTokens = 0;
    char* token;
    int length;

    while ((token = strtok(resume, " \t\n\r\f\v.,!?;:\"'"))!= NULL) {
        length = strlen(token);
        if (numTokens >= MAX_TOKENS) {
            printf("Error: Too many tokens.\n");
            exit(1);
        }
        tokens[numTokens].token = strdup(token);
        tokens[numTokens].length = length;
        numTokens++;
    }

    return numTokens;
}