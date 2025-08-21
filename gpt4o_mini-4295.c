//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Function prototypes
void analyzeMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int count);
bool isSpam(char *message);
void displayResults(int spamCount, int totalCount);

// Main function
int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int messageCount = 0;

    printf("🛑 Spam Detection System Activated! 🛑\n");
    printf("Enter messages (type 'exit' to finish):\n");

    while (messageCount < MAX_MESSAGES) {
        printf("Message %d: ", messageCount + 1);
        fgets(messages[messageCount], MAX_LENGTH, stdin);
        
        // Remove the newline character
        size_t len = strlen(messages[messageCount]);
        if (len > 0 && messages[messageCount][len - 1] == '\n') {
            messages[messageCount][len - 1] = '\0';
        }
        
        // Break if user types "exit"
        if (strcmp(messages[messageCount], "exit") == 0) {
            break;
        }
        messageCount++;
    }

    analyzeMessages(messages, messageCount);

    return 0;
}

// Analyze all messages to determine the spam count
void analyzeMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    int spamCount = 0;

    for (int i = 0; i < count; i++) {
        if (isSpam(messages[i])) {
            printf("🚫 Spam detected in message %d: \"%s\"\n", i + 1, messages[i]);
            spamCount++;
        }
    }
    
    displayResults(spamCount, count);
}

// Check if a message is spam based on simple rules
bool isSpam(char *message) {
    char *spamIndicators[] = {"free", "money", "win", "click", "offer", "buy now", "urgent", "winner", "prize", NULL};
    
    for (int i = 0; spamIndicators[i] != NULL; i++) {
        if (strstr(message, spamIndicators[i]) != NULL) {
            return true;
        }
    }
    
    return false;
}

// Display the final results of the spam analysis
void displayResults(int spamCount, int totalCount) {
    printf("\n=== Spam Analysis Report ===\n");
    printf("Total messages analyzed: %d\n", totalCount);
    printf("Total spam messages detected: %d\n", spamCount);
    
    if (spamCount > 0) {
        printf("🚨 Warning: Suspicious spam percentage: %.2f%% 🚨\n", (float)spamCount / totalCount * 100);
    } else {
        printf("🎉 All messages are clean! No spam detected! 🎉\n");
    }
}