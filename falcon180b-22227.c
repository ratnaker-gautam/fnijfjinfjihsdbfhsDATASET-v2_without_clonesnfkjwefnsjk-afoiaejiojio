//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int len;
} token_t;

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *resume_file = "resume.txt";
    token_t tokens[MAX_TOKENS];
    int num_tokens = 0;

    fp = fopen(resume_file, "r");
    if (fp == NULL) {
        printf("Error: could not open resume file.\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        char *token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: maximum number of tokens exceeded.\n");
                exit(1);
            }
            tokens[num_tokens].token = strdup(token);
            tokens[num_tokens].len = strlen(token);
            num_tokens++;
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(fp);

    printf("Number of tokens: %d\n", num_tokens);

    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s\n", i, tokens[i].token);
    }

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].token);
    }

    return 0;
}