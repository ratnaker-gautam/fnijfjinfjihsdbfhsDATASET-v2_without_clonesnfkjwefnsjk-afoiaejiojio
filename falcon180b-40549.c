//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *name;
    char *value;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: too many tokens\n");
        exit(1);
    }

    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

char *get_token_value(char *name) {
    int i;

    for (i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i].name, name) == 0) {
            return tokens[i].value;
        }
    }

    return NULL;
}

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *token;
    char *delim = " \t\r\n";

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open resume file\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(line, delim);

        while (token!= NULL) {
            if (strncmp(token, "Name:", 5) == 0) {
                add_token("name", token + 5);
            } else if (strncmp(token, "Email:", 6) == 0) {
                add_token("email", token + 6);
            } else if (strncmp(token, "Phone:", 6) == 0) {
                add_token("phone", token + 6);
            } else if (strncmp(token, "Education:", 9) == 0) {
                add_token("education", token + 9);
            } else if (strncmp(token, "Experience:", 9) == 0) {
                add_token("experience", token + 9);
            }

            token = strtok(NULL, delim);
        }
    }

    fclose(fp);

    printf("Name: %s\n", get_token_value("name"));
    printf("Email: %s\n", get_token_value("email"));
    printf("Phone: %s\n", get_token_value("phone"));
    printf("Education: %s\n", get_token_value("education"));
    printf("Experience: %s\n", get_token_value("experience"));

    return 0;
}