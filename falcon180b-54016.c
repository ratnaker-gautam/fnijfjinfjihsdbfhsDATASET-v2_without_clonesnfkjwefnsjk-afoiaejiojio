//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *name;
    char *value;
} Token;

Token tokens[MAX_TOKENS];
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

int main() {
    FILE *fp;
    char line[1000];
    char *token;
    int in_section = 0;
    char section_name[MAX_TOKEN_LEN];

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    while (fgets(line, 1000, fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            if (in_section) {
                add_token(token, section_name);
            } else {
                add_token(token, "");
            }
            token = strtok(NULL, ":");
        }
        in_section =!in_section;
    }

    fclose(fp);

    printf("Name: %s\n", tokens[0].value);
    printf("Email: %s\n", tokens[1].value);
    printf("Phone: %s\n", tokens[2].value);
    printf("Address: %s\n", tokens[3].value);

    for (int i = 4; i < num_tokens; i++) {
        printf("Section: %s\n", tokens[i].name);
        printf("Content:\n%s\n", tokens[i+1].value);
    }

    return 0;
}