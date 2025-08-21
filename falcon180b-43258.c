//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000

typedef struct {
    char *name;
    char *value;
} Token;

Token *tokens = NULL;
int num_tokens = 0;

void add_token(char *name, char *value) {
    Token *new_token = (Token *) malloc(sizeof(Token));
    new_token->name = strdup(name);
    new_token->value = strdup(value);
    tokens[num_tokens++] = *new_token;
}

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    char delim[] = " \t\r\n\a";

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, delim);

        while (token!= NULL) {
            if (isalpha(token[0])) {
                add_token(token, "");
            }

            token = strtok(NULL, delim);
        }
    }

    fclose(fp);

    // Print tokens
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }

    return 0;
}