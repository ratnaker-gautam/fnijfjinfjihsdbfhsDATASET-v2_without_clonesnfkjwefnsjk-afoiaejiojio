//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *name;
    int line_number;
} token_t;

int num_tokens = 0;
token_t tokens[MAX_TOKENS];

void add_token(char *name, int line_number) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens!\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].line_number = line_number;
    num_tokens++;
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *token;
    int line_number = 1;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            add_token(token, line_number);
            token = strtok(NULL, " \t\n\r\f\v");
        }
        line_number++;
    }

    fclose(fp);

    printf("Tokens found:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].name, tokens[i].line_number);
    }

    return 0;
}