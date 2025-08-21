//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORD_COUNT 5

// Spam keywords
const char *spam_keywords[SPAM_KEYWORD_COUNT] = {
    "FREE", "WIN", "CLICK", "BUY NOW", "LIMITED TIME"
};

// Function prototypes
void classify_messages(const char *filename);
int is_spam(const char *message);

int main() {
    const char *filename = "messages.txt";

    printf("Welcome to the C Spam Detection System!\n");
    printf("Now processing messages from %s...\n\n", filename);
    classify_messages(filename);

    return 0;
}

// Function to classify messages from a file
void classify_messages(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char message[MAX_LENGTH];
    int msg_count = 0;

    printf("Classifying messages...\n");

    while (fgets(message, sizeof(message), file)) {
        // Remove trailing newline character
        message[strcspn(message, "\n")] = '\0';

        if (is_spam(message)) {
            printf("Spam: %s\n", message);
        } else {
            printf("Not Spam: %s\n", message);
        }

        msg_count++;
        if (msg_count >= MAX_MESSAGES) {
            break; // Limit to MAX_MESSAGES
        }
    }

    fclose(file);
    printf("\nProcessed %d messages.\n", msg_count);
}

// Function to check if a message is spam based on keywords
int is_spam(const char *message) {
    for (int i = 0; i < SPAM_KEYWORD_COUNT; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1; // Message is spam
        }
    }
    return 0; // Message is not spam
}