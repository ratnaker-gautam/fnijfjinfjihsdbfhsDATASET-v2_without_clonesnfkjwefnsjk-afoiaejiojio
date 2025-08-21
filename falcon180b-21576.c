//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *name;
    char *value;
} token_t;

typedef struct {
    token_t tokens[MAX_TOKENS];
    int num_tokens;
} resume_t;

void add_token(resume_t *resume, char *name, char *value) {
    if (resume->num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    resume->tokens[resume->num_tokens].name = strdup(name);
    resume->tokens[resume->num_tokens].value = strdup(value);
    resume->num_tokens++;
}

void parse_line(char *line, resume_t *resume) {
    char *token = strtok(line, ":");
    while (token!= NULL) {
        char *name = strtok(token, "=");
        char *value = strtok(NULL, ":");
        if (name == NULL || value == NULL) {
            printf("Error: Invalid token format.\n");
            exit(1);
        }
        add_token(resume, name, value);
        token = strtok(NULL, ":");
    }
}

void print_resume(resume_t *resume) {
    for (int i = 0; i < resume->num_tokens; i++) {
        printf("%s: %s\n", resume->tokens[i].name, resume->tokens[i].value);
    }
}

int main() {
    resume_t resume;
    memset(&resume, 0, sizeof(resume_t));

    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    char line[MAX_TOKEN_LEN];
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        parse_line(line, &resume);
    }

    fclose(fp);

    print_resume(&resume);

    return 0;
}