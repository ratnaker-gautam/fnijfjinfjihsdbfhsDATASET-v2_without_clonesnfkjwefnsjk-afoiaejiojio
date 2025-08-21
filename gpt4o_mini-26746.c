//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 1000

typedef struct {
    char message[MAX_LENGTH];
    int count;
} SpamMessage;

SpamMessage spamPatterns[MAX_MESSAGES];
int spamPatternCount = 0;

// Function to add a spam message pattern
void addSpamPattern(const char *pattern) {
    if (spamPatternCount < MAX_MESSAGES) {
        strncpy(spamPatterns[spamPatternCount].message, pattern, MAX_LENGTH);
        spamPatterns[spamPatternCount].count = 0;
        spamPatternCount++;
    } else {
        printf("Warning: Maximum spam patterns reached!\n");
    }
}

// Function to check if a message contains any spam patterns
bool isSpamMessage(const char *message) {
    for (int i = 0; i < spamPatternCount; i++) {
        if (strstr(message, spamPatterns[i].message) != NULL) {
            spamPatterns[i].count++;
            return true;
        }
    }
    return false;
}

// Function to display spam statistics
void displaySpamStats() {
    printf("\nSpam Detection Statistics:\n");
    for (int i = 0; i < spamPatternCount; i++) {
        if (spamPatterns[i].count > 0) {
            printf("Pattern: '%s' - Detected: %d times\n", spamPatterns[i].message, spamPatterns[i].count);
        }
    }
}

// Function to load spam patterns from a file
void loadSpamPatterns(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open spam patterns file");
        return;
    }
    
    char buffer[MAX_LENGTH];
    while (fgets(buffer, sizeof(buffer), file)) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove new line character
        addSpamPattern(buffer);
    }
    
    fclose(file);
}

// Function to process incoming messages
void processMessages() {
    char message[MAX_LENGTH];
    printf("Enter messages (type 'exit' to stop):\n");

    while (true) {
        printf("> ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = 0; // Remove new line character
        
        if (strcmp(message, "exit") == 0) {
            break;
        }

        if (isSpamMessage(message)) {
            printf("Spam detected: '%s'\n", message);
        } else {
            printf("Message is clean: '%s'\n", message);
        }
    }
}

int main() {
    // Load predefined spam patterns
    loadSpamPatterns("spam_patterns.txt");

    // Start processing messages
    processMessages();

    // Display the statistics on spam detection
    displaySpamStats();
    
    return 0;
}