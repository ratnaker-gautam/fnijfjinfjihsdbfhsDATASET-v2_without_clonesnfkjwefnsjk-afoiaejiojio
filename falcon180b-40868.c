//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 64

typedef struct {
    char *token;
    int freq;
} Token;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char token[MAX_TOKEN_LEN];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        int len = strlen(line);
        char *p = line;
        while (p < line + len && isspace(*p)) {
            p++;
        }
        if (p >= line + len) {
            continue;
        }
        while (p < line + len &&!isspace(*p)) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens\n");
                fclose(fp);
                return 1;
            }
            strncpy(token, p, MAX_TOKEN_LEN - 1);
            token[MAX_TOKEN_LEN - 1] = '\0';
            tokens[num_tokens++] = (Token) {
               .token = strdup(token),
               .freq = 1
            };
            p += strlen(token);
            if (p >= line + len) {
                break;
            }
            if (isspace(*p)) {
                p++;
            }
        }
    }

    fclose(fp);

    printf("Total tokens: %d\n", num_tokens);
    for (i = 0; i < num_tokens; i++) {
        printf("%d. %s (%d)\n", i + 1, tokens[i].token, tokens[i].freq);
    }

    return 0;
}