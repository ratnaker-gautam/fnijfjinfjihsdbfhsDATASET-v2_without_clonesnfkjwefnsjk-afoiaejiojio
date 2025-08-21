//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *token;
    int count;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *token) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        exit(1);
    }
    tokens[num_tokens].token = strdup(token);
    tokens[num_tokens].count = 1;
    num_tokens++;
}

int is_spam(char *message) {
    int i, j;
    int spam_count = 0;
    int total_count = 0;

    for (i = 0; i < num_tokens; i++) {
        total_count += tokens[i].count;
    }

    for (i = 0; i < strlen(message); i++) {
        for (j = 0; j < num_tokens; j++) {
            if (strstr(message + i, tokens[j].token)!= NULL) {
                spam_count += tokens[j].count;
                break;
            }
        }
    }

    if (spam_count >= total_count / 2) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char message[MAX_TOKEN_LENGTH];
    int is_spam_result;

    printf("Enter message to check for spam:\n");
    fgets(message, MAX_TOKEN_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    is_spam_result = is_spam(message);

    if (is_spam_result) {
        printf("Message is spam.\n");
    } else {
        printf("Message is not spam.\n");
    }

    return 0;
}