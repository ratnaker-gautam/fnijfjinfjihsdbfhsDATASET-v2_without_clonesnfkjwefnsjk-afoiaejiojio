//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Function to check if a string contains a particular substring
int contains(char *str, char *substr) {
    int len_str = strlen(str);
    int len_substr = strlen(substr);

    for (int i = 0; i <= len_str - len_substr; i++) {
        if (strncmp(str + i, substr, len_substr) == 0) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a string is a spam message
int is_spam(char *str) {
    // Check for common spam keywords
    char *keywords[] = {"free", "win", "cash", "prize", "urgent", "act now"};

    for (int i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
        if (contains(str, keywords[i])) {
            return 1;
        }
    }

    // Check for exclamation marks
    int num_exclamations = 0;

    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == '!') {
            num_exclamations++;
        }
    }

    if (num_exclamations > 2) {
        return 1;
    }

    // Check for all caps
    int is_all_caps = 1;

    for (int i = 0; i < strlen(str); i++) {
        if (str[i] < 'A' || str[i] > 'Z') {
            is_all_caps = 0;
            break;
        }
    }

    if (is_all_caps) {
        return 1;
    }

    return 0;
}

int main() {
    // Get the input message from the user
    char message[MAX_LEN];
    printf("Enter the message: ");
    fgets(message, MAX_LEN, stdin);

    // Check if the message is spam
    int is_spam_result = is_spam(message);

    // Print the result
    if (is_spam_result) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}