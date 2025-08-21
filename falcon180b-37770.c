//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *token;
    int length;
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int num_tokens;
} Resume;

void init_resume(Resume *r) {
    r->num_tokens = 0;
}

void add_token(Resume *r, char *token, int length) {
    if (r->num_tokens >= MAX_TOKENS) {
        printf("Error: maximum number of tokens exceeded\n");
        exit(1);
    }
    r->tokens[r->num_tokens] = (Token) {
       .token = token,
       .length = length
    };
    r->num_tokens++;
}

void print_tokens(Resume *r) {
    for (int i = 0; i < r->num_tokens; i++) {
        printf("%s (%d)\n", r->tokens[i].token, r->tokens[i].length);
    }
}

int main() {
    char line[MAX_TOKEN_LENGTH];
    char *token;
    char *resume = NULL;
    size_t len = 0;
    ssize_t read;
    int in_name = 0;
    int in_email = 0;
    int in_phone = 0;

    Resume r;
    init_resume(&r);

    while ((read = getline(&line, &len, stdin))!= -1) {
        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (in_name) {
                add_token(&r, token, strlen(token));
                in_name = 0;
            } else if (in_email) {
                add_token(&r, token, strlen(token));
                in_email = 0;
            } else if (in_phone) {
                add_token(&r, token, strlen(token));
                in_phone = 0;
            } else if (strcmp(token, "Name:") == 0) {
                in_name = 1;
            } else if (strcmp(token, "Email:") == 0) {
                in_email = 1;
            } else if (strcmp(token, "Phone:") == 0) {
                in_phone = 1;
            }
            token = strtok(NULL, " \t\r\n");
        }
    }

    print_tokens(&r);

    free(resume);
    return 0;
}