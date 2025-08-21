//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a spam message.
#define MAX_SPAM_LENGTH 1024

// Define the minimum number of spam keywords required for a message to be considered spam.
#define MIN_SPAM_KEYWORDS 3

// Define the list of spam keywords.
const char *spam_keywords[] = {
    "free",
    "money",
    "win",
    "prize",
    "offer",
    "click",
    "now",
    "today",
    "urgent",
    "important"
};

// Get the number of spam keywords that appear in a message.
int get_spam_keyword_count(const char *message) {
    int count = 0;

    for (int i = 0; i < sizeof(spam_keywords) / sizeof(const char *); i++) {
        if (strstr(message, spam_keywords[i])) {
            count++;
        }
    }

    return count;
}

// Check if a message is spam.
int is_spam(const char *message) {
    int spam_keyword_count = get_spam_keyword_count(message);

    if (spam_keyword_count >= MIN_SPAM_KEYWORDS) {
        return 1;
    } else {
        return 0;
    }
}

// Main function.
int main() {
    char message[MAX_SPAM_LENGTH];

    // Get the message from the user.
    printf("Enter a message: ");
    fgets(message, MAX_SPAM_LENGTH, stdin);

    // Convert the message to lowercase.
    for (int i = 0; i < strlen(message); i++) {
        message[i] = tolower(message[i]);
    }

    // Check if the message is spam.
    if (is_spam(message)) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}