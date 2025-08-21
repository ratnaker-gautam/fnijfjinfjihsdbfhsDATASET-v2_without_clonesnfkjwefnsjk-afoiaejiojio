//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a spam message
#define MAX_SPAM_LENGTH 1024

// Define the number of spam keywords to check for
#define NUM_SPAM_KEYWORDS 10

// Define the spam keywords
const char *spamKeywords[] = {
    "free", "money", "win", "prize", "offer",
    "click", "here", "now", "urgent", "important"
};

// Define the number of spam trigger words to check for
#define NUM_SPAM_TRIGGER_WORDS 5

// Define the spam trigger words
const char *spamTriggerWords[] = {
    "!", "?", "$", "#", "*"
};

// Function to check if a message contains any spam keywords
int checkForSpamKeywords(const char *message) {
    for (int i = 0; i < NUM_SPAM_KEYWORDS; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a message contains any spam trigger words
int checkForSpamTriggerWords(const char *message) {
    for (int i = 0; i < NUM_SPAM_TRIGGER_WORDS; i++) {
        if (strchr(message, spamTriggerWords[i]) != NULL) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a message is spam
int isSpam(const char *message) {
    if (strlen(message) > MAX_SPAM_LENGTH) {
        return 1;
    }

    if (checkForSpamKeywords(message)) {
        return 1;
    }

    if (checkForSpamTriggerWords(message)) {
        return 1;
    }

    return 0;
}

// Main function
int main() {
    // Get the message from the user
    char message[MAX_SPAM_LENGTH];
    printf("Enter the message: ");
    fgets(message, MAX_SPAM_LENGTH, stdin);

    // Check if the message is spam
    if (isSpam(message)) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}