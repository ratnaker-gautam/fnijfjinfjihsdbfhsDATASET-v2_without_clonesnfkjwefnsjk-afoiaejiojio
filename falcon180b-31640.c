//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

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
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LENGTH];
    char *token;
    char *name;
    char *value;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LENGTH, fp)!= NULL) {
        token = strtok(line, "\t");
        while (token!= NULL) {
            name = strtok(token, ":");
            value = strtok(NULL, ":");
            if (name!= NULL && value!= NULL) {
                add_token(name, value);
            }
            token = strtok(NULL, "\t");
        }
    }

    fclose(fp);

    printf("Name: %s\n", tokens[0].value);
    printf("Address: %s\n", tokens[1].value);
    printf("Phone: %s\n", tokens[2].value);
    printf("Email: %s\n", tokens[3].value);

    return 0;
}