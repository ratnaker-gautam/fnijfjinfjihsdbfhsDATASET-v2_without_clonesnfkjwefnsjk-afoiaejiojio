//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct token {
    char *text;
    int length;
} Token;

void tokenize(char *text, Token *tokens) {
    int i = 0;
    char *token = strtok(text, " \t\n\r\f\v");
    while (token!= NULL) {
        if (i >= MAX_TOKENS) {
            printf("Error: Too many tokens.\n");
            exit(1);
        }
        if (strlen(token) > MAX_TOKEN_LENGTH) {
            printf("Error: Token too long.\n");
            exit(1);
        }
        tokens[i].text = token;
        tokens[i].length = strlen(token);
        i++;
        token = strtok(NULL, " \t\n\r\f\v");
    }
}

int main() {
    FILE *file;
    char *filename = "resume.txt";
    char *line = NULL;
    size_t len = 0;
    Token tokens[MAX_TOKENS];

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while ((getline(&line, &len, file))!= -1) {
        tokenize(line, tokens);
        for (int i = 0; i < MAX_TOKENS; i++) {
            printf("%s\n", tokens[i].text);
        }
    }

    free(line);
    fclose(file);

    return 0;
}