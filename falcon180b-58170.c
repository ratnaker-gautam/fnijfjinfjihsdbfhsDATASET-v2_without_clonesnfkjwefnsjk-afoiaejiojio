//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

// Function to split a string into tokens
void split_string(char* str, char** tokens) {
    int num_tokens = 0;
    char* token = strtok(str, " \t\r\n\f\v");
    while (token!= NULL) {
        tokens[num_tokens] = token;
        num_tokens++;
        if (num_tokens >= MAX_TOKENS) {
            break;
        }
        token = strtok(NULL, " \t\r\n\f\v");
    }
}

// Function to calculate the spam score of a message
int calculate_spam_score(char** tokens, int num_tokens) {
    int spam_score = 0;
    for (int i = 0; i < num_tokens; i++) {
        char* token = tokens[i];
        if (strcasecmp(token, "viagra") == 0) {
            spam_score += 10;
        } else if (strcasecmp(token, "cialis") == 0) {
            spam_score += 5;
        } else if (strcasecmp(token, "free") == 0) {
            spam_score += 3;
        } else if (strcasecmp(token, "money") == 0) {
            spam_score += 2;
        } else if (strcasecmp(token, "earn") == 0) {
            spam_score += 1;
        }
    }
    return spam_score;
}

// Function to classify a message as spam or not
bool is_spam(char** tokens, int num_tokens) {
    int spam_score = calculate_spam_score(tokens, num_tokens);
    if (spam_score >= 10) {
        return true;
    } else {
        return false;
    }
}

int main() {
    char message[MAX_TOKEN_LEN] = "Viagra Free Money";
    char* tokens[MAX_TOKENS];
    split_string(message, tokens);
    if (is_spam(tokens, strlen(message))) {
        printf("Spam detected\n");
    } else {
        printf("Not spam\n");
    }
    return 0;
}