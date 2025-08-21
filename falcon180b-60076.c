//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int freq;
} Token;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1000];
    char *p;
    Token tokens[MAX_TOKENS];
    int i, j, k, ntokens;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", argv[1]);
        exit(1);
    }

    ntokens = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        p = line;
        while (*p!= '\0' && isspace(*p)) {
            p++;
        }
        if (*p == '\0') {
            continue;
        }
        while (*p!= '\0' &&!isspace(*p)) {
            if (ntokens >= MAX_TOKENS) {
                printf("Error: too many tokens\n");
                exit(1);
            }
            tokens[ntokens].token = p;
            p += strlen(p);
            while (*p!= '\0' && isspace(*p)) {
                p++;
            }
            if (*p == '\0') {
                break;
            }
            ntokens++;
        }
    }

    for (i = 0; i < ntokens; i++) {
        for (j = i + 1; j < ntokens; j++) {
            if (strcmp(tokens[i].token, tokens[j].token) == 0) {
                tokens[i].freq += tokens[j].freq;
                tokens[j].freq = 0;
            }
        }
    }

    for (i = 0; i < ntokens; i++) {
        if (tokens[i].freq > 0) {
            printf("%s: %d\n", tokens[i].token, tokens[i].freq);
        }
    }

    fclose(fp);
    return 0;
}