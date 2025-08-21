//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 5

// Function prototypes
bool isSpam(char *message);
void toLowerCase(char *str);
void loadMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int *messageCount);

const char *spamKeywords[SPAM_KEYWORDS] = {
    "win",
    "free",
    "click here",
    "guaranteed",
    "offer"
};

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int messageCount = 0;

    // Load messages from user input
    loadMessages(messages, &messageCount);

    // Process each message for spam detection
    for (int i = 0; i < messageCount; i++) {
        printf("Message %d: \"%s\"\n", i + 1, messages[i]);
        if (isSpam(messages[i])) {
            printf("Result: SPAM detected!\n\n");
        } else {
            printf("Result: No spam detected.\n\n");
        }
    }

    return 0;
}

// Function to determine if a message is spam
bool isSpam(char *message) {
    // Convert message to lower case
    char lowerMessage[MAX_LENGTH];
    strcpy(lowerMessage, message);
    toLowerCase(lowerMessage);

    // Check for spam keywords
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(lowerMessage, spamKeywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Function to convert string to lower case
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to load messages from user input
void loadMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int *messageCount) {
    printf("Enter messages to check for spam (type 'END' to stop):\n");
    while (*messageCount < MAX_MESSAGES) {
        printf("Message %d: ", *messageCount + 1);
        fgets(messages[*messageCount], MAX_LENGTH, stdin);
        
        // Remove the newline character from input
        messages[*messageCount][strcspn(messages[*messageCount], "\n")] = 0;

        // Check for termination input
        if (strcmp(messages[*messageCount], "END") == 0) {
            break;
        }

        (*messageCount)++;
    }
}