//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

char *tokens[MAX_TOKENS];
int num_tokens;

void tokenize(char *text) {
    char *token;
    int i = 0;
    num_tokens = 0;

    token = strtok(text, ",.!?;:\"'");
    while (token!= NULL) {
        if (num_tokens >= MAX_TOKENS) {
            printf("Error: Too many tokens!\n");
            exit(1);
        }
        tokens[num_tokens] = malloc(MAX_TOKEN_LEN);
        strcpy(tokens[num_tokens], token);
        num_tokens++;
        token = strtok(NULL, ",.!?;:\"'");
    }
}

int is_spam(char *text) {
    int i, j;
    double spam_score = 0.0;

    tokenize(text);

    for (i = 0; i < num_tokens; i++) {
        for (j = 0; j < num_tokens; j++) {
            if (i == j) {
                continue;
            }
            if (strcmp(tokens[i], tokens[j]) == 0) {
                spam_score += 1.0;
            }
        }
    }

    if (spam_score >= 0.5) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (is_spam(input)) {
            printf("%s is spam!\n", input);
        } else {
            printf("%s is not spam.\n", input);
        }
    }
    return 0;
}