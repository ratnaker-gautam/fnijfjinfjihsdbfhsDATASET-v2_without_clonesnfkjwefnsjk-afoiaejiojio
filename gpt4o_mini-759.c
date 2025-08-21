//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_MESSAGE_LENGTH 256
#define MAX_SPAM_KEYWORDS 10

// Structure to hold the spam detection configuration
typedef struct {
    char spamKeywords[MAX_SPAM_KEYWORDS][30];
    int keywordCount;
} SpamConfig;

// Function prototypes
void loadSpamKeywords(SpamConfig *config);
void detectSpamMessages(char messages[][MAX_MESSAGE_LENGTH], int messageCount, const SpamConfig *config);
int isSpamMessage(const char *message, const SpamConfig *config);

int main() {
    // A configuration for spam keywords
    SpamConfig config;
    config.keywordCount = 0;

    // Load spam keywords from the configuration
    loadSpamKeywords(&config);

    // Sample messages to test spam detection
    char messages[MAX_MESSAGES][MAX_MESSAGE_LENGTH] = {
        "Congratulations! You've won a lottery.",
        "Hello friend, how are you today?",
        "Get rich quick with our investment opportunity!",
        "This is just a casual message.",
        "You have won a free gift card!",
        "Important: Update your account information.",
        "Let's catch up over coffee this weekend.",
        "Claim your prize now by clicking this link!",
        "Don't miss out on an exclusive offer just for you.",
        "Reminder for our meeting next week."
    };

    int messageCount = 10;

    // Detect spam messages from the provided list
    detectSpamMessages(messages, messageCount, &config);

    return 0;
}

// Function to load spam keywords
void loadSpamKeywords(SpamConfig *config) {
    // Hardcoded spam keywords for demonstration
    strcpy(config->spamKeywords[0], "win");
    strcpy(config->spamKeywords[1], "prize");
    strcpy(config->spamKeywords[2], "congratulations");
    strcpy(config->spamKeywords[3], "free");
    strcpy(config->spamKeywords[4], "click here");
    strcpy(config->spamKeywords[5], "exclusive");
    strcpy(config->spamKeywords[6], "offer");
    strcpy(config->spamKeywords[7], "important");
    strcpy(config->spamKeywords[8], "investment");
    strcpy(config->spamKeywords[9], "urgent");
    
    config->keywordCount = 10;
}

// Function to detect spam messages
void detectSpamMessages(char messages[][MAX_MESSAGE_LENGTH], int messageCount, const SpamConfig *config) {
    printf("Spam Detection Results:\n");

    for (int i = 0; i < messageCount; i++) {
        if (isSpamMessage(messages[i], config)) {
            printf("Message #%d: [SPAM] '%s'\n", i + 1, messages[i]);
        } else {
            printf("Message #%d: [NOT SPAM] '%s'\n", i + 1, messages[i]);
        }
    }
}

// Function to determine if a message is spam
int isSpamMessage(const char *message, const SpamConfig *config) {
    for (int i = 0; i < config->keywordCount; i++) {
        // Check if the message contains any of the spam keywords
        if (strstr(message, config->spamKeywords[i]) != NULL) {
            return 1; // It's a spam message
        }
    }
    return 0; // Not a spam message
}