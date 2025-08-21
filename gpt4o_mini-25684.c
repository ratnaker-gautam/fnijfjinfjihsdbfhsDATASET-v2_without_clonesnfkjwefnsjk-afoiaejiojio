//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256

// List of keywords that we consider as spam indicators
const char *spamKeywords[] = {
    "win", "prize", "money", "free", "urgent", "limited time",
    "call now", "act now", "click here", "subscribe", "buy now"
};
const int spamKeywordCount = sizeof(spamKeywords) / sizeof(spamKeywords[0]);

// Function to check for spam in a given message
bool isSpam(char *message) {
    for (int i = 0; i < spamKeywordCount; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return true; // We've found a spam keyword!
        }
    }
    return false; // No spam keywords found
}

// Function to display a friendly welcome message
void displayWelcomeMessage() {
    printf("🌈 Welcome to the Happy Spam Detection System! 🌈\n");
    printf("--------------------------------------------------\n");
    printf("Please enter your messages one by one. Type 'exit' to finish!\n");
}

// Function to collect messages from the user
void collectMessages(char messages[MAX_MESSAGES][MESSAGE_LENGTH], int *count) {
    char input[MESSAGE_LENGTH];
    while (*count < MAX_MESSAGES) {
        printf("Enter message #%d: ", *count + 1);
        fgets(input, MESSAGE_LENGTH, stdin);

        // Remove the newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break; // Exit condition
        }

        strncpy(messages[*count], input, MESSAGE_LENGTH);
        (*count)++;
    }
}

// Function to analyze and display results
void analyzeMessages(char messages[MAX_MESSAGES][MESSAGE_LENGTH], int count) {
    printf("\n🎉 Analyzing your messages...\n");
    printf("----------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("Message #%d: \"%s\" - ", i + 1, messages[i]);
        if (isSpam(messages[i])) {
            printf("🚫 Detected as Spam! 🚫\n");
        } else {
            printf("✅ This message looks good! ✅\n");
        }
    }
    printf("🎈 Thank you for using the Happy Spam Detection System! 🎈\n");
}

int main() {
    char messages[MAX_MESSAGES][MESSAGE_LENGTH];
    int count = 0;

    displayWelcomeMessage();
    collectMessages(messages, &count);
    analyzeMessages(messages, count);

    return 0;
}