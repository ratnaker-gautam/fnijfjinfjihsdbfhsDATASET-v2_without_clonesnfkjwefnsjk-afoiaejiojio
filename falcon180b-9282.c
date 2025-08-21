//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_TOKENS 100

typedef struct {
    char *token;
    int count;
} Token;

int compare_tokens(const void *a, const void *b) {
    Token *token_a = (Token *) a;
    Token *token_b = (Token *) b;
    return strcmp(token_a->token, token_b->token);
}

void count_tokens(char *line, Token *tokens, int num_tokens) {
    char *token = strtok(line, " ");
    while (token!= NULL && num_tokens > 0) {
        int i;
        for (i = 0; i < num_tokens; i++) {
            if (strcmp(token, tokens[i].token) == 0) {
                tokens[i].count++;
                break;
            }
        }
        if (i == num_tokens) {
            tokens[num_tokens - 1].token = strdup(token);
            tokens[num_tokens - 1].count = 1;
            num_tokens++;
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    FILE *logfile;
    char line[MAX_LINE_SIZE];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;
    int i;

    // Initialize tokens
    tokens[num_tokens].token = strdup("GET");
    tokens[num_tokens].count = 0;
    num_tokens++;
    tokens[num_tokens].token = strdup("POST");
    tokens[num_tokens].count = 0;
    num_tokens++;
    tokens[num_tokens].token = strdup("PUT");
    tokens[num_tokens].count = 0;
    num_tokens++;
    tokens[num_tokens].token = strdup("DELETE");
    tokens[num_tokens].count = 0;
    num_tokens++;

    // Open logfile
    logfile = fopen("access.log", "r");
    if (logfile == NULL) {
        printf("Error: Could not open logfile.\n");
        exit(1);
    }

    // Count tokens
    while (fgets(line, MAX_LINE_SIZE, logfile)!= NULL) {
        count_tokens(line, tokens, num_tokens);
    }

    // Sort tokens by count
    qsort(tokens, num_tokens, sizeof(Token), compare_tokens);

    // Print results
    printf("HTTP Method\tCount\n");
    for (i = 0; i < num_tokens; i++) {
        printf("%s\t%d\n", tokens[i].token, tokens[i].count);
    }

    // Close logfile
    fclose(logfile);

    return 0;
}