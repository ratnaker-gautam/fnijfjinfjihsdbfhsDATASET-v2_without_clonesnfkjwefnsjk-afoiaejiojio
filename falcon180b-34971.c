//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *name;
    int line_number;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, int line_number) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].line_number = line_number;
    num_tokens++;
}

void print_tokens() {
    printf("Tokens:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d)\n", tokens[i].name, tokens[i].line_number);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    char line[MAX_TOKEN_LENGTH];
    int line_number = 1;

    while (fgets(line, MAX_TOKEN_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            add_token(token, line_number);
            token = strtok(NULL, " \t\n\r\f\v");
        }
        line_number++;
    }

    fclose(file);

    print_tokens();

    return 0;
}