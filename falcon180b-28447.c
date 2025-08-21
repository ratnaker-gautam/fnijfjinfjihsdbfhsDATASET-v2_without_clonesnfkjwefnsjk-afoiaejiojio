//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char *token;
    int token_length;
} Token;

void tokenize(char *line, Token *tokens) {
    int i = 0;
    char *word = strtok(line, ",.-");
    while (word!= NULL) {
        if (i >= MAX_TOKENS) {
            printf("Error: Maximum number of tokens exceeded.\n");
            exit(1);
        }
        tokens[i].token = word;
        tokens[i].token_length = strlen(word);
        i++;
        word = strtok(NULL, ",.-");
    }
}

void print_tokens(Token *tokens) {
    for (int i = 0; i < MAX_TOKENS; i++) {
        if (tokens[i].token!= NULL) {
            printf("%s (%d)\n", tokens[i].token, tokens[i].token_length);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_TOKEN_LENGTH];
    Token tokens[MAX_TOKENS];

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LENGTH, file)!= NULL) {
        tokenize(line, tokens);
        print_tokens(tokens);
    }

    fclose(file);
    return 0;
}