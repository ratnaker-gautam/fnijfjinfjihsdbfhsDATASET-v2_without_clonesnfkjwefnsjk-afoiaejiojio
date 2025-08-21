//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *name;
    int value;
} Token;

void add_token(Token *tokens, int count, char *name, int value) {
    if (count >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[count].name = strdup(name);
    tokens[count].value = value;
    count++;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    char line[1024];
    char *token;
    int count = 0;
    Token tokens[MAX_TOKENS];

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (count >= MAX_TOKEN_LEN) {
                printf("Error: Too many tokens\n");
                fclose(file);
                return 1;
            }
            if (isalpha(token[0])) {
                add_token(tokens, count, token, 0);
            } else if (isdigit(token[0])) {
                add_token(tokens, count, token, atoi(token));
            } else {
                printf("Error: Invalid token '%s'\n", token);
                fclose(file);
                return 1;
            }
            token = strtok(NULL, " \t\r\n");
            count++;
        }
    }

    fclose(file);

    printf("Tokens:\n");
    for (int i = 0; i < count; i++) {
        printf("%s = %d\n", tokens[i].name, tokens[i].value);
    }

    return 0;
}