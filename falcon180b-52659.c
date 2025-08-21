//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to remove punctuation from a string
void remove_punctuation(char* str) {
    int len = strlen(str);
    char* new_str = (char*) malloc(len + 1);
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (!isalnum(str[i])) {
            continue;
        }
        new_str[j++] = tolower(str[i]);
    }
    new_str[j] = '\0';
    strcpy(str, new_str);
    free(new_str);
}

// Function to tokenize a string
void tokenize(char* str, char* tokens[], int max_tokens) {
    char* token = strtok(str, " ");
    int count = 0;
    while (token!= NULL && count < max_tokens) {
        tokens[count++] = token;
        token = strtok(NULL, " ");
    }
}

// Function to calculate the spam score of an email
int spam_score(char* email) {
    int score = 0;
    char* tokens[100];
    int num_tokens = 0;
    tokenize(email, tokens, 100);
    for (int i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i], "viagra") == 0 || strcmp(tokens[i], "cialis") == 0) {
            score += 5;
        } else if (strcmp(tokens[i], "free") == 0 || strcmp(tokens[i], "cheap") == 0) {
            score += 3;
        } else if (strcmp(tokens[i], "earn") == 0 || strcmp(tokens[i], "money") == 0) {
            score += 2;
        }
    }
    return score;
}

int main() {
    // Example email to check
    char* email = "Get rich quick and buy viagra now for free!";

    // Remove punctuation and convert to lowercase
    remove_punctuation(email);

    // Calculate spam score
    int score = spam_score(email);

    // Print result
    if (score >= 10) {
        printf("SPAM!\n");
    } else {
        printf("Not spam.\n");
    }

    return 0;
}