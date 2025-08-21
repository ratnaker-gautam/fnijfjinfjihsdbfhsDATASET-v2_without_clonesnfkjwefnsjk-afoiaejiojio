//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

typedef struct {
    char *token;
    int line_number;
} Token;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    int num_tokens = 0;
    Token tokens[MAX_TOKENS];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int token_index = 0;
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens on line %d\n", line_number);
                return 1;
            }
            tokens[token_index].token = strdup(token);
            tokens[token_index].line_number = line_number;
            token_index++;
            num_tokens++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
        line_number++;
    }

    fclose(file);

    printf("Line\tTokens\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%d\t%s\n", tokens[i].line_number, tokens[i].token);
    }

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].token);
    }

    return 0;
}