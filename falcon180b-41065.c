//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

enum {
    TOKEN_NAME,
    TOKEN_EMAIL,
    TOKEN_PHONE,
    TOKEN_ADDRESS,
    TOKEN_EDUCATION,
    TOKEN_WORK_EXPERIENCE,
    TOKEN_SKILLS,
    TOKEN_LANGUAGES,
    TOKEN_CERTIFICATIONS
};

struct token {
    int type;
    char value[MAX_TOKEN_LEN];
};

void tokenize(char *text, struct token tokens[]) {
    int num_tokens = 0;
    char *token_start = text;

    while (num_tokens < MAX_TOKENS && *token_start!= '\0') {
        if (isspace(*token_start)) {
            token_start++;
            continue;
        }

        char *token_end = token_start;
        while (!isspace(*token_end) && token_end - token_start < MAX_TOKEN_LEN) {
            token_end++;
        }

        strncpy(tokens[num_tokens].value, token_start, MAX_TOKEN_LEN);
        tokens[num_tokens].value[token_end - token_start] = '\0';
        tokens[num_tokens].type = TOKEN_NAME;
        num_tokens++;

        token_start = token_end;
    }
}

void print_tokens(struct token tokens[]) {
    for (int i = 0; i < MAX_TOKENS; i++) {
        if (tokens[i].type!= TOKEN_NAME) {
            continue;
        }

        printf("%s\n", tokens[i].value);
    }
}

int main() {
    FILE *fp;
    char text[10000];
    struct token tokens[MAX_TOKENS];

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    fseek(fp, 0L, SEEK_END);
    int file_size = ftell(fp);
    rewind(fp);

    fread(text, file_size, 1, fp);
    fclose(fp);

    tokenize(text, tokens);
    print_tokens(tokens);

    return 0;
}