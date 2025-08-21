//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *name;
    int value;
} Token;

int num_tokens = 0;
Token tokens[MAX_TOKENS];

void add_token(char *name, int value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = value;
    num_tokens++;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    char line[MAX_TOKEN_LEN];
    char *token;
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                add_token(token, 1);
            } else {
                add_token(token, 0);
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    printf("Total tokens: %d\n", num_tokens);
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].name, tokens[i].value);
    }

    return 0;
}