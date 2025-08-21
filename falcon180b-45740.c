//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *token;
    int count;
} Token;

int compare_tokens(const void *a, const void *b) {
    Token *token1 = (Token *) a;
    Token *token2 = (Token *) b;
    return strcmp(token1->token, token2->token);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(2);
    }

    char line[MAX_TOKEN_LENGTH];
    while (fgets(line, MAX_TOKEN_LENGTH, file)!= NULL) {
        Token tokens[MAX_TOKENS];
        int num_tokens = 0;
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL && num_tokens < MAX_TOKENS) {
            tokens[num_tokens].token = strdup(token);
            tokens[num_tokens].count = 1;
            num_tokens++;
            token = strtok(NULL, " \t\r\n");
        }
        qsort(tokens, num_tokens, sizeof(Token), compare_tokens);
        for (int i = 0; i < num_tokens; i++) {
            printf("%s: %d\n", tokens[i].token, tokens[i].count);
        }
    }

    fclose(file);
    return 0;
}