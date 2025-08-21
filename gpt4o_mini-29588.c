//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 10

// Function to check if a message is spam
int isSpam(const char *message, const char *spamKeywords[]) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // Spam detected
        }
    }
    return 0; // No spam
}

int main() {
    char *spamKeywords[SPAM_KEYWORDS] = {
        "free",
        "winner",
        "cash",
        "prize",
        "urgent",
        "offer",
        "click",
        "buy now",
        "subscribe",
        "limited time"
    };

    char messages[MAX_MESSAGES][MAX_LENGTH];
    int messageCount = 0;
    char input[10];
    
    printf("Welcome to the Spam Detection System!\n");
    
    // Input messages from the user
    while (messageCount < MAX_MESSAGES) {
        printf("Enter a message (or 'exit' to quit): ");
        fgets(messages[messageCount], MAX_LENGTH, stdin);
        
        // Remove the newline character from the end of the string
        messages[messageCount][strcspn(messages[messageCount], "\n")] = 0;
        
        if (strcmp(messages[messageCount], "exit") == 0) {
            break;
        }
        
        messageCount++;
    }

    printf("\nAnalyzing messages for spam...\n");
    
    // Analyze each message for spam
    for (int i = 0; i < messageCount; i++) {
        if (isSpam(messages[i], spamKeywords)) {
            printf("Message %d: '%s' - Spam detected!\n", i + 1, messages[i]);
        } else {
            printf("Message %d: '%s' - No spam found.\n", i + 1, messages[i]);
        }
    }

    printf("\nAnalysis complete. Thank you for using the Spam Detection System!\n");
    
    return 0;
}