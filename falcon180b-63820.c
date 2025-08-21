//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

struct token {
    char *value;
    int length;
};

void init_tokens(struct token *tokens) {
    int i;
    for (i = 0; i < MAX_TOKENS; i++) {
        tokens[i].value = NULL;
        tokens[i].length = 0;
    }
}

int add_token(struct token *tokens, char *value, int length) {
    int i;
    for (i = 0; i < MAX_TOKENS; i++) {
        if (tokens[i].value == NULL) {
            tokens[i].value = value;
            tokens[i].length = length;
            return i;
        }
    }
    return -1;
}

int main() {
    FILE *input_file;
    char *line = NULL;
    size_t line_size = 0;
    struct token tokens[MAX_TOKENS];
    int num_tokens = 0;
    int i;

    init_tokens(tokens);

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (getline(&line, &line_size, input_file)!= -1) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            int length = strlen(word);
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: too many tokens.\n");
                exit(1);
            }
            int token_index = add_token(tokens, word, length);
            num_tokens++;
            word = strtok(NULL, " ");
        }
    }

    for (i = 0; i < num_tokens; i++) {
        printf("%s\n", tokens[i].value);
    }

    fclose(input_file);
    return 0;
}