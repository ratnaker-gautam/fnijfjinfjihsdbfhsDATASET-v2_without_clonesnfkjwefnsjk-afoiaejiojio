//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} Token;

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    if (argc!= 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, " \t\n\r");

        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens in line\n");
                return 1;
            }

            tokens[num_tokens].name = strdup(token);
            tokens[num_tokens].value = NULL;

            num_tokens++;

            token = strtok(NULL, " \t\n\r");
        }
    }

    fclose(fp);

    // Print token values
    for (int i = 0; i < num_tokens; i++) {
        if (tokens[i].value!= NULL) {
            printf("%s: %s\n", tokens[i].name, tokens[i].value);
        } else {
            printf("%s\n", tokens[i].name);
        }
    }

    return 0;
}