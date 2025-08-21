//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Function to read messages from a file
void readMessages(const char *filename, char messages[MAX_MESSAGES][MAX_LENGTH], int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open messages file");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (*count < MAX_MESSAGES && fgets(messages[*count], MAX_LENGTH, file)) {
        messages[*count][strcspn(messages[*count], "\n")] = 0; // Remove newline character
        (*count)++;
    }

    fclose(file);
}

// Function to check for spam in a message
bool isSpam(const char *message) {
    const char *spamIndicators[] = {
        "free money", "click here", "subscribe", "earn cash", "buy now", "limited time",
        "winner", "call now", "urgent", "act fast"
    };

    for (int i = 0; i < sizeof(spamIndicators) / sizeof(spamIndicators[0]); i++) {
        if (strstr(message, spamIndicators[i])) {
            return true;
        }
    }
    return false;
}

// Function to filter out spam messages
void filterSpamMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    printf("\nFiltered Messages (non-spam):\n");
    for (int i = 0; i < count; i++) {
        if (!isSpam(messages[i])) {
            printf(" - %s\n", messages[i]);
        } else {
            printf(" [SPAM] %s\n", messages[i]);
        }
    }
}

// Function to categorize messages
void categorizeMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    int spamCount = 0, nonSpamCount = 0;
    
    for (int i = 0; i < count; i++) {
        if (isSpam(messages[i])) {
            spamCount++;
        } else {
            nonSpamCount++;
        }
    }

    printf("\nSummary of Message Categorization:\n");
    printf(" Total Messages: %d\n", count);
    printf(" Spam Messages: %d\n", spamCount);
    printf(" Non-Spam Messages: %d\n", nonSpamCount);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <messages_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char messages[MAX_MESSAGES][MAX_LENGTH];
    int messageCount;

    readMessages(argv[1], messages, &messageCount);
    filterSpamMessages(messages, messageCount);
    categorizeMessages(messages, messageCount);

    return EXIT_SUCCESS;
}