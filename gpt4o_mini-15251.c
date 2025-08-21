//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// List of spam keywords
const char *spamKeywords[] = {
    "free", "win", "prize", "winner", "money", 
    "click", "buy", "limited time", "urgent", "offer" 
};

bool isSpam(const char *message) {
    // Check if the message contains any of the spam keywords
    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return true; // Found a spam keyword
        }
    }
    return false; // No spam keywords found
}

void displayMessage(const char *message, bool spam) {
    if (spam) {
        printf("\n🚫 Spam Alert! The following message was detected as spam:\n");
    } else {
        printf("\n😊 This message is safe to read:\n");
    }
    printf("%s\n", message);
}

void logMessage(const char *message, bool spam) {
    FILE *file = fopen("spam_log.txt", "a");
    if (file == NULL) {
        printf("😱 Unable to open log file!\n");
        return;
    }
    fprintf(file, "%s - %s\n", message, spam ? "Spam" : "Not Spam");
    fclose(file);
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int messageCount = 0;

    printf("🎉 Welcome to the Happy Spam Detection System! 🎉\n");
    
    while (messageCount < MAX_MESSAGES) {
        printf("Please enter a message (or type 'exit' to quit): ");
        fgets(messages[messageCount], MAX_LENGTH, stdin);
        
        // Remove the newline character from the end of the message
        messages[messageCount][strcspn(messages[messageCount], "\n")] = 0;

        if (strcmp(messages[messageCount], "exit") == 0) {
            break; // Exit loop if the user types 'exit'
        }

        bool spam = isSpam(messages[messageCount]);
        displayMessage(messages[messageCount], spam);
        logMessage(messages[messageCount], spam);
        
        messageCount++;
    }

    printf("\n🌟 Thank you for using the Happy Spam Detection System! 🌟\n");
    printf("Your messages have been processed and logged!\n");

    return 0;
}