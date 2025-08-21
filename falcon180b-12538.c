//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *value;
    int length;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *value, int length) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens++] = (Token) {
       .value = value,
       .length = length
    };
}

void parse_name(char *str) {
    int i = 0;
    while (isalnum(str[i])) {
        i++;
    }
    add_token(str, i);
}

void parse_email(char *str) {
    int i = 0;
    while (isalnum(str[i]) || str[i] == '@' || str[i] == '.') {
        i++;
    }
    add_token(str, i);
}

void parse_phone(char *str) {
    int i = 0;
    while (isdigit(str[i])) {
        i++;
    }
    add_token(str, i);
}

int main() {
    char line[MAX_TOKEN_LEN];
    while (fgets(line, MAX_TOKEN_LEN, stdin)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (strcmp(token, "name") == 0) {
                token = strtok(NULL, " ");
                parse_name(token);
            } else if (strcmp(token, "email") == 0) {
                token = strtok(NULL, " ");
                parse_email(token);
            } else if (strcmp(token, "phone") == 0) {
                token = strtok(NULL, " ");
                parse_phone(token);
            }
            token = strtok(NULL, " ");
        }
    }
    for (int i = 0; i < num_tokens; i++) {
        printf("%s\n", tokens[i].value);
    }
    return 0;
}