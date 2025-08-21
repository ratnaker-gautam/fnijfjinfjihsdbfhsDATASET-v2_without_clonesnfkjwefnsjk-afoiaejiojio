//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 64
#define MAX_TOKENS 128

typedef struct {
    char name[MAX_TOKEN_LENGTH];
    char type[MAX_TOKEN_LENGTH];
} Token;

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    if (argc != 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening resume file");
        return 1;
    }

    printf("---------------------\n");
    printf("Resume Parser 3000!\n");
    printf("---------------------\n");

    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        token_count = 0;
        token = strtok(line, " \t\n");
        while (token != NULL) {
            strcpy(tokens[token_count].name, token);
            token = strtok(NULL, " \t\n");
            if (token != NULL) {
                strcpy(tokens[token_count].type, token);
                token_count++;
            }
        }

        if (token_count > 1) {
            printf("%s: %s\n", tokens[0].name, tokens[1].type);
        }

        for (int i = 2; i < token_count; i++) {
            printf("%s: %s\n", tokens[i].name, tokens[i].type);
        }

        memset(tokens, 0, sizeof(tokens));
    }

    fclose(fp);

    printf("---------------------\n");
    printf("Resume Parsing Complete!\n");
    printf("---------------------\n");

    return 0;
}