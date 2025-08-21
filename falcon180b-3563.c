//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 512
#define MAX_TOKENS 64
#define MAX_TOKEN_SIZE 64

typedef struct {
    char *key;
    char *value;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens;

void add_token(char *key, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: exceeded maximum number of tokens\n");
        exit(1);
    }
    tokens[num_tokens].key = key;
    tokens[num_tokens].value = value;
    num_tokens++;
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *token;
    char *key, *value;
    int i;

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file\n");
        exit(1);
    }

    num_tokens = 0;
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        token = strtok(line, "\t\r\n");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: exceeded maximum number of tokens\n");
                exit(1);
            }
            if (strlen(token) >= MAX_TOKEN_SIZE) {
                printf("Error: token is too long\n");
                exit(1);
            }
            key = strtok(token, ":");
            value = strtok(NULL, ":");
            if (key == NULL || value == NULL) {
                printf("Error: token is malformed\n");
                exit(1);
            }
            add_token(key, value);
            token = strtok(NULL, "\t\r\n");
        }
    }

    for (i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].key, tokens[i].value);
    }

    fclose(file);
    return 0;
}