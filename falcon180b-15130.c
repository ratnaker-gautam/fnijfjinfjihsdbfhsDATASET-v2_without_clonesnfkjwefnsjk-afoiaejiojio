//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

// Function to tokenize the input string
void tokenize(char *input, char **tokens) {
    char *token = strtok(input, " \t\n\r\f\v.,!?;:");
    int count = 0;

    while (token!= NULL) {
        if (count >= MAX_TOKENS) {
            break;
        }

        strncpy(tokens[count], token, MAX_TOKEN_LEN);
        tokens[count][MAX_TOKEN_LEN - 1] = '\0';
        count++;

        token = strtok(NULL, " \t\n\r\f\v.,!?;:");
    }
}

// Function to calculate the spam score
int calculateSpamScore(char **tokens) {
    int score = 0;
    int i;

    for (i = 0; i < MAX_TOKENS; i++) {
        if (tokens[i] == NULL) {
            break;
        }

        if (strcasecmp(tokens[i], "viagra") == 0) {
            score += 10;
        } else if (strcasecmp(tokens[i], "cialis") == 0) {
            score += 10;
        } else if (strcasecmp(tokens[i], "levitra") == 0) {
            score += 10;
        } else if (strcasecmp(tokens[i], "spam") == 0) {
            score -= 10;
        } else if (strcasecmp(tokens[i], "notspam") == 0) {
            score -= 10;
        }
    }

    return score;
}

// Function to classify the email as spam or not spam
char classifyEmail(int score) {
    if (score >= 30) {
        return 'S';
    } else {
        return 'N';
    }
}

int main() {
    char input[1024];
    char *tokens[MAX_TOKENS];
    int score;
    char classification;

    printf("Enter the email content: ");
    fgets(input, sizeof(input), stdin);

    tokenize(input, tokens);
    score = calculateSpamScore(tokens);
    classification = classifyEmail(score);

    if (classification == 'S') {
        printf("Email classified as spam.\n");
    } else {
        printf("Email classified as not spam.\n");
    }

    return 0;
}