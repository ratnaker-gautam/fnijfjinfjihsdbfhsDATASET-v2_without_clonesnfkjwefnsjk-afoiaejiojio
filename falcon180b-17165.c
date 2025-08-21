//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *name;
    int count;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

char *read_line(FILE *fp) {
    char *line = NULL;
    size_t len = 0;
    getline(&line, &len, fp);
    return line;
}

void parse_token(char *str) {
    int len = strlen(str);
    for (int i = 0; i < num_tokens; i++) {
        if (strcasecmp(str, tokens[i].name) == 0) {
            tokens[i].count++;
            break;
        }
    }
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    if (len >= MAX_TOKEN_LEN) {
        printf("Error: Token too long.\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(str);
    tokens[num_tokens].count = 1;
    num_tokens++;
}

void print_tokens() {
    printf("Skills:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].name, tokens[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    char *line = read_line(fp);
    while (line!= NULL) {
        parse_token(line);
        free(line);
        line = read_line(fp);
    }
    fclose(fp);
    print_tokens();
    return 0;
}