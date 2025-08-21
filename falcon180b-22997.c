//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100
#define DELIMITER " \t\r\n\a"

char *tokens[MAX_TOKENS];
int num_tokens = 0;

void tokenize(char *line) {
    char *token = strtok(line, DELIMITER);
    while (token!= NULL) {
        if (num_tokens >= MAX_TOKENS) {
            printf("Error: Too many tokens\n");
            exit(1);
        }
        tokens[num_tokens] = strdup(token);
        num_tokens++;
        token = strtok(NULL, DELIMITER);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        exit(1);
    }

    char line[MAX_TOKEN_LEN];
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        tokenize(line);
    }

    fclose(fp);

    // Print tokens
    printf("Tokens:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s\n", tokens[i]);
    }

    return 0;
}