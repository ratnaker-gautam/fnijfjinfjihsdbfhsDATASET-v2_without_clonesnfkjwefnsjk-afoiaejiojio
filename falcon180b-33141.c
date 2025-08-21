//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *token;
    int length;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *str, int len) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        exit(1);
    }
    Token token = {.token = str,.length = len};
    tokens[num_tokens++] = token;
}

void parse_resume(char *text) {
    char *pos = text;
    while (*pos) {
        if (isspace(*pos)) {
            // Skip whitespace
            pos++;
            continue;
        }
        char *start = pos;
        while (*pos &&!isspace(*pos)) {
            pos++;
        }
        int len = pos - start;
        if (len > 0) {
            add_token(start, len);
        }
    }
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].token, tokens[i].length);
    }
}

int main() {
    char resume[100000];
    printf("Enter resume text:\n");
    fgets(resume, sizeof(resume), stdin);
    parse_resume(resume);
    print_tokens();
    return 0;
}