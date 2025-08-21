//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100
#define MIN_TOKEN_LEN 3
#define SPAM_THRESHOLD 0.8

// Function to tokenize a string
void tokenize(char *str, char **tokens, int *num_tokens) {
    char *p = strtok(str, ",.?!;:");
    int i = 0;

    while (p!= NULL) {
        if (i >= MAX_TOKENS) {
            printf("Warning: Maximum number of tokens reached.\n");
            break;
        }

        if (strlen(p) < MIN_TOKEN_LEN) {
            p = strtok(NULL, ",.?!;:");
            continue;
        }

        tokens[i] = malloc(strlen(p) + 1);
        strcpy(tokens[i], p);
        i++;

        if (i >= MAX_TOKENS) {
            printf("Warning: Maximum number of tokens reached.\n");
            break;
        }

        p = strtok(NULL, ",.?!;:");
    }

    *num_tokens = i;
}

// Function to calculate the spam score of a message
double calculate_spam_score(char **tokens, int num_tokens) {
    double score = 0.0;
    int i;

    for (i = 0; i < num_tokens; i++) {
        if (isalpha(tokens[i][0])) {
            score += 1.0;
        } else if (isdigit(tokens[i][0])) {
            score -= 1.0;
        } else {
            score += 0.5;
        }
    }

    return score;
}

// Function to classify a message as spam or not spam
char classify_message(double spam_score) {
    if (spam_score >= SPAM_THRESHOLD) {
        return 'S';
    } else {
        return 'N';
    }
}

int main() {
    char message[1000];
    char *tokens[MAX_TOKENS];
    int num_tokens;

    printf("Enter a message to classify as spam or not spam:\n");
    fgets(message, sizeof(message), stdin);

    tokenize(message, tokens, &num_tokens);
    double spam_score = calculate_spam_score(tokens, num_tokens);
    char classification = classify_message(spam_score);

    printf("Spam score: %.2f\n", spam_score);
    printf("Classification: %c\n", classification);

    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i]);
    }

    return 0;
}