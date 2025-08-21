//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a spam message
#define MAX_SPAM_LENGTH 10000

// Define the maximum number of spam keywords
#define MAX_KEYWORDS 100

// Define the spam keywords
const char *spam_keywords[] = {
    "free",
    "money",
    "win",
    "prize",
    "offer",
    "click",
    "urgent",
    "important",
    "limited time",
    "act now"
};

// Define the number of spam keywords
const int num_keywords = sizeof(spam_keywords) / sizeof(spam_keywords[0]);

// Check if a message is spam
int is_spam(const char *message) {
    // Check if the message is too long
    if (strlen(message) > MAX_SPAM_LENGTH) {
        return 1;
    }

    // Check if the message contains any spam keywords
    for (int i = 0; i < num_keywords; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1;
        }
    }

    // The message is not spam
    return 0;
}

// Main function
int main() {
    // Get the message from the user
    char message[MAX_SPAM_LENGTH + 1];
    printf("Enter the message: ");
    fgets(message, MAX_SPAM_LENGTH + 1, stdin);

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