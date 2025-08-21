//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_LINE_SIZE 1000

typedef struct {
    char *token;
    int len;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *str, int len) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].token = str;
    tokens[num_tokens].len = len;
    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].token, tokens[i].len);
    }
}

int main() {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL) {
        int len = strlen(line);
        char *ptr = line;
        while (*ptr!= '\0') {
            if (isalpha(*ptr)) {
                int start = ptr - line;
                while (isalpha(*ptr)) {
                    ptr++;
                }
                add_token(line + start, ptr - line - start);
            } else {
                ptr++;
            }
        }
        if (num_tokens > 0) {
            printf("Tokens:\n");
            print_tokens();
            num_tokens = 0;
        }
    }
    return 0;
}