//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 2048
#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 64

typedef struct {
    char *text;
    int length;
} Token;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (!file) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, ",.;?!:");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Too many tokens, maximum is %d\n", MAX_TOKENS);
                return 1;
            }
            if (strlen(token) >= MAX_TOKEN_LENGTH) {
                printf("Token '%s' is too long, maximum length is %d\n", token, MAX_TOKEN_LENGTH);
                return 1;
            }
            tokens[num_tokens].text = strdup(token);
            tokens[num_tokens].length = strlen(token);
            num_tokens++;
            token = strtok(NULL, ",.;?!:");
        }
    }

    fclose(file);

    printf("Number of tokens: %d\n", num_tokens);
    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: '%s' (%d characters)\n", i, tokens[i].text, tokens[i].length);
    }

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].text);
    }

    return 0;
}