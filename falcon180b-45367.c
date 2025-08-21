//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *token;
    int token_len;
} token_t;

typedef struct {
    int num_tokens;
    token_t tokens[MAX_TOKENS];
} resume_t;

void tokenize(char *input, int input_len, resume_t *resume);
void print_tokens(resume_t *resume);
int main() {
    char input[MAX_TOKEN_LENGTH];
    resume_t resume;

    printf("Enter your resume:\n");
    fgets(input, MAX_TOKEN_LENGTH, stdin);

    tokenize(input, strlen(input), &resume);
    printf("Your resume contains the following tokens:\n");
    print_tokens(&resume);

    return 0;
}

void tokenize(char *input, int input_len, resume_t *resume) {
    int i = 0;
    char *token = input;
    char *delimiters = " \t\n\r\f\v";

    while (i < MAX_TOKENS && (token = strtok(token, delimiters))) {
        int token_len = strlen(token);
        if (token_len > MAX_TOKEN_LENGTH) {
            printf("Error: token too long\n");
            exit(1);
        }
        resume->tokens[i].token = malloc(token_len + 1);
        strncpy(resume->tokens[i].token, token, token_len);
        resume->tokens[i].token_len = token_len;
        i++;
    }
    resume->num_tokens = i;
}

void print_tokens(resume_t *resume) {
    int i;

    for (i = 0; i < resume->num_tokens; i++) {
        printf("%s\n", resume->tokens[i].token);
    }
}