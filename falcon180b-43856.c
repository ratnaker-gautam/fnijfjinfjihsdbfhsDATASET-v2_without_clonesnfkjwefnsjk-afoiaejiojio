//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} token_t;

typedef struct {
    int num_tokens;
    token_t tokens[MAX_TOKENS];
} resume_t;

void tokenize(char *line, token_t *token) {
    int i = 0;
    char *start = line;
    char *end = strchr(line, ':');
    if (end == NULL) {
        token->name = start;
        token->value = "";
    } else {
        *end = '\0';
        token->name = start;
        token->value = end + 1;
    }
}

int compare_tokens(const void *a, const void *b) {
    const token_t *ta = a;
    const token_t *tb = b;
    return strcmp(ta->name, tb->name);
}

void sort_tokens(token_t tokens[], int num_tokens) {
    qsort(tokens, num_tokens, sizeof(token_t), compare_tokens);
}

void print_tokens(token_t tokens[], int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    resume_t resume;
    int num_tokens = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        tokenize(line, &resume.tokens[num_tokens]);
        num_tokens++;
    }

    fclose(fp);

    sort_tokens(resume.tokens, num_tokens);
    print_tokens(resume.tokens, num_tokens);

    return 0;
}