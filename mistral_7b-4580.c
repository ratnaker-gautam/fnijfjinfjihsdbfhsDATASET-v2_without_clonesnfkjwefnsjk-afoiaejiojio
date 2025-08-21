//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define NUM_TOKENS 10

typedef struct {
    char token[50];
    int next;
} token_t;

void process_line(char line[], token_t tokens[]) {
    int current_token = 0;
    int i = 0, j = 0;
    char word[MAX_LINE_LENGTH];

    while (line[i] != '\0') {
        while (isspace(line[i])) {
            i++;
        }

        strncpy(word, &line[i], sizeof(word) - 1);
        word[sizeof(word) - 1] = '\0';

        if (strlen(word) > 0) {
            strcpy(tokens[current_token].token, word);
            tokens[current_token++].next = (current_token < NUM_TOKENS) ? current_token : -1;
        }

        i += strlen(word) + 1;

        while (!isspace(line[i]) && line[i] != '\0') {
            i++;
        }
    }

    tokens[current_token].next = -1;
}

int main() {
    char input_line[MAX_LINE_LENGTH];
    token_t tokens[NUM_TOKENS];

    while (fgets(input_line, MAX_LINE_LENGTH, stdin) != NULL) {
        process_line(input_line, tokens);

        int i = 0;
        while (tokens[i].next != -1) {
            printf("%s --> %d\n", tokens[i].token, tokens[i].next);
            i = tokens[i].next;
        }
        printf("%s --> %d\n", tokens[i].token, -1);
    }

    return 0;
}