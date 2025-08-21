//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} token_t;

int num_tokens = 0;
token_t tokens[MAX_TOKENS];

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].name = name;
    tokens[num_tokens].value = value;
    num_tokens++;
}

void parse_line(char *line) {
    char *token = strtok(line, ":");
    while (token!= NULL) {
        if (num_tokens >= MAX_TOKENS) {
            printf("Error: Too many tokens\n");
            exit(1);
        }
        add_token(token, strtok(NULL, ":"));
        token = strtok(NULL, ":");
    }
}

void print_tokens() {
    printf("Name\tValue\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s\t%s\n", tokens[i].name, tokens[i].value);
    }
}

int main() {
    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open file\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        parse_line(line);
    }

    fclose(fp);
    print_tokens();

    return 0;
}