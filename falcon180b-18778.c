//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *name;
    char *value;
} token_t;

typedef struct {
    int num_tokens;
    token_t tokens[MAX_TOKENS];
} resume_t;

void init_resume(resume_t *r) {
    r->num_tokens = 0;
}

void add_token(resume_t *r, char *name, char *value) {
    if (r->num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    r->tokens[r->num_tokens].name = strdup(name);
    r->tokens[r->num_tokens].value = strdup(value);
    r->num_tokens++;
}

void print_tokens(resume_t *r) {
    for (int i = 0; i < r->num_tokens; i++) {
        printf("%s: %s\n", r->tokens[i].name, r->tokens[i].value);
    }
}

void free_resume(resume_t *r) {
    for (int i = 0; i < r->num_tokens; i++) {
        free(r->tokens[i].name);
        free(r->tokens[i].value);
    }
}

void parse_line(resume_t *r, char *line) {
    char *token = strtok(line, ":");
    while (token!= NULL) {
        char *name = strtok(NULL, ":");
        char *value = strtok(NULL, ":");
        if (name!= NULL && value!= NULL) {
            add_token(r, name, value);
        }
        token = strtok(NULL, ":");
    }
}

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    resume_t r;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    init_resume(&r);

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        parse_line(&r, line);
    }

    print_tokens(&r);

    fclose(fp);
    free_resume(&r);

    return 0;
}