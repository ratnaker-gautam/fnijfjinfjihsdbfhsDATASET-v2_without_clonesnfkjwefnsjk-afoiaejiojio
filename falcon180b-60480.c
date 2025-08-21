//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_TOKENS 100
#define MAX_RESUME_LENGTH 10000

typedef struct {
    char *name;
    char *value;
} token_t;

typedef struct {
    int num_tokens;
    token_t tokens[MAX_TOKENS];
} line_t;

typedef struct {
    int num_lines;
    line_t lines[MAX_LINE_LENGTH];
} resume_t;

void add_token(line_t *line, char *token) {
    if (line->num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens in line.\n");
        exit(1);
    }
    line->tokens[line->num_tokens++] = (token_t) {
       .name = strdup(token),
       .value = NULL
    };
}

void add_line(resume_t *resume, char *line) {
    if (resume->num_lines >= MAX_LINE_LENGTH) {
        printf("Error: Too many lines in resume.\n");
        exit(1);
    }
    line_t *new_line = &resume->lines[resume->num_lines++];
    new_line->num_tokens = 0;
    char *token = strtok(line, " ");
    while (token!= NULL) {
        add_token(new_line, token);
        token = strtok(NULL, " ");
    }
}

int main() {
    resume_t resume;
    resume.num_lines = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        add_line(&resume, line);
    }
    return 0;
}