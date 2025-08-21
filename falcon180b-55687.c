//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *text;
    int len;
} Token;

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;
    int i;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        if (num_tokens >= MAX_TOKENS) {
            printf("Error: Too many tokens.\n");
            exit(1);
        }
        // Split line into tokens
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens.\n");
                exit(1);
            }
            tokens[num_tokens].text = token;
            tokens[num_tokens].len = strlen(token);
            num_tokens++;
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    // Print tokens
    printf("Tokens:\n");
    for (i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].text, tokens[i].len);
    }

    return 0;
}