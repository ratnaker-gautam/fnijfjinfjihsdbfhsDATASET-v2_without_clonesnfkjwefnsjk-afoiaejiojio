//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *name;
    char *value;
} token;

token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

void parse_line(char *line) {
    char *token_start = line;
    while (*token_start!= '\0') {
        if (isspace(*token_start)) {
            // Skip whitespace
            *token_start = '\0';
            token_start++;
        } else {
            char *token_end = token_start;
            while (!isspace(*token_end) && token_end < line + strlen(line)) {
                token_end++;
            }
            *token_end = '\0';
            add_token(token_start, token_end);
            token_start = token_end + 1;
        }
    }
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }
}

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        parse_line(line);
    }
    fclose(fp);
    print_tokens();
    return 0;
}