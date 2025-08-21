//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINES 1000
#define MAX_TOKEN_LENGTH 100

// Struct to hold token information
typedef struct {
    char *token;
    int count;
} token_t;

// Function to split a line into tokens
void split_line(char *line, token_t tokens[], int num_tokens) {
    char *token = strtok(line, " ");
    int i = 0;
    while (token!= NULL && i < num_tokens) {
        tokens[i].token = strdup(token);
        tokens[i].count = 1;
        i++;
        token = strtok(NULL, " ");
    }
}

// Function to count the occurrences of each token
void count_tokens(token_t tokens[], int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        char *token = tokens[i].token;
        FILE *file = fopen("logfile.txt", "r");
        if (file == NULL) {
            printf("Error: could not open log file.\n");
            exit(1);
        }
        char line[MAX_LOG_LINES];
        while (fgets(line, MAX_LOG_LINES, file)!= NULL) {
            split_line(line, tokens, num_tokens);
        }
        fclose(file);
        for (int j = 0; j < num_tokens; j++) {
            if (strcmp(tokens[j].token, token) == 0) {
                tokens[i].count += tokens[j].count;
            }
        }
    }
}

// Function to print the results
void print_results(token_t tokens[], int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].token, tokens[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s token1 [token2...]\n", argv[0]);
        return 1;
    }
    int num_tokens = argc - 1;
    token_t tokens[num_tokens];
    for (int i = 0; i < num_tokens; i++) {
        tokens[i].token = argv[i + 1];
    }
    count_tokens(tokens, num_tokens);
    print_results(tokens, num_tokens);
    return 0;
}