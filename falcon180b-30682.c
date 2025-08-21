//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *name;
    int line_number;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, int line_number) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens++] = (token_t) {
       .name = strdup(name),
       .line_number = line_number
    };
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_TOKEN_LENGTH];
    int line_number = 1;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (strlen(token) > 0) {
                add_token(token, line_number);
            }
            token = strtok(NULL, " \t\r\n");
        }
        line_number++;
    }

    fclose(file);

    printf("Tokens:\n");
    for (int i = 0; i < num_tokens; i++) {
        printf("%d: %s\n", tokens[i].line_number, tokens[i].name);
    }

    return 0;
}