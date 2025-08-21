//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char *token;
    int length;
    int line_number;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *token, int length, int line_number) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }

    tokens[num_tokens].token = token;
    tokens[num_tokens].length = length;
    tokens[num_tokens].line_number = line_number;

    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s\n", i, tokens[i].token);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    int line_number = 1;
    char line[MAX_TOKEN_LENGTH];
    while (fgets(line, MAX_TOKEN_LENGTH, file)!= NULL) {
        int length = strlen(line);
        for (int i = 0; i < length; i++) {
            if (line[i] == '\n') {
                line_number++;
            } else if (isalpha(line[i])) {
                char token[MAX_TOKEN_LENGTH];
                int j = 0;
                while (isalpha(line[i]) && j < MAX_TOKEN_LENGTH) {
                    token[j++] = tolower(line[i++]);
                }
                token[j] = '\0';
                add_token(token, strlen(token), line_number);
            }
        }
    }

    fclose(file);

    print_tokens();

    return 0;
}