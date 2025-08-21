//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100
#define MAX_LINE_LEN 1000

typedef struct {
    char *name;
    int line_num;
} Token;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *token;
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;
    int line_num = 1;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens on line %d.\n", line_num);
                return 1;
            }
            tokens[num_tokens].name = strdup(token);
            tokens[num_tokens].line_num = line_num;
            num_tokens++;
            token = strtok(NULL, " \t\r\n");
        }
        line_num++;
    }

    fclose(fp);

    printf("Tokens:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].name, tokens[i].line_num);
    }

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].name);
    }

    return 0;
}