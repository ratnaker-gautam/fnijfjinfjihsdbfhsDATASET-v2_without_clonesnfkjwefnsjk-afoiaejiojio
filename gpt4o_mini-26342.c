//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 1000
#define MAX_LENGTH 256

// Function to check for spam keywords
bool contains_spam_keywords(const char *message, const char *spam_keywords[], int keyword_count) {
    for (int i = 0; i < keyword_count; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return true; // Found a spam keyword
        }
    }
    return false; // No spam keywords found
}

// Function to read messages from a file
int read_messages(const char *filename, char messages[MAX_MESSAGES][MAX_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    int count = 0;
    while (count < MAX_MESSAGES && fgets(messages[count], MAX_LENGTH, file)) {
        messages[count][strcspn(messages[count], "\n")] = '\0'; // Remove new line character
        count++;
    }

    fclose(file);
    return count; // Return number of messages read
}

// Function to detect and display spam messages
void detect_spam_messages(char messages[MAX_MESSAGES][MAX_LENGTH], int message_count, const char *spam_keywords[], int keyword_count) {
    printf("Spam Messages Detected:\n");
    bool spam_found = false;
    for (int i = 0; i < message_count; i++) {
        if (contains_spam_keywords(messages[i], spam_keywords, keyword_count)) {
            printf("Spam: %s\n", messages[i]);
            spam_found = true;
        }
    }

    if (!spam_found) {
        printf("No spam messages detected.\n");
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check for proper usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *spam_keywords[] = {
        "free money", "click here", "subscribe", 
        "buy now", "limited time offer", "winner", 
        "lowest price", "act now", "urgent",
        "100% satisfied", "guaranteed", "risk-free"
    };
    int keyword_count = sizeof(spam_keywords) / sizeof(spam_keywords[0]);

    char messages[MAX_MESSAGES][MAX_LENGTH];
    int message_count = read_messages(argv[1], messages);
    if (message_count < 0) {
        return EXIT_FAILURE;
    }

    detect_spam_messages(messages, message_count, spam_keywords, keyword_count);
    return EXIT_SUCCESS;
}