//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char *name;
    char *value;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens;

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    char line[256];
    char *token;
    char *name;
    char *value;
    int in_section = 0;
    int section_count = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (line[0] == '\n' || line[0] == '\r')
            continue;

        if (line[0] == '[') {
            in_section = 1;
            section_count++;
        } else if (line[0] == ']') {
            in_section = 0;
        }

        if (in_section) {
            token = strtok(line, "=");
            if (token == NULL)
                continue;

            name = strtok(NULL, "=");
            if (name == NULL)
                continue;

            value = strtok(NULL, "\n");
            if (value == NULL)
                continue;

            add_token(name, value);
        }
    }

    fclose(fp);

    if (num_tokens == 0) {
        printf("Error: No tokens found\n");
        return 1;
    }

    printf("Name\tValue\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s\t%s\n", tokens[i].name, tokens[i].value);
    }

    return 0;
}