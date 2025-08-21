//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define BLACKLIST_SIZE 10
#define THRESHOLD 5

// Struct to represent a futuristic Logger
typedef struct {
    char *messages[BLACKLIST_SIZE];
    int count;
} Logger;

// Add a message to the logger
void logger_add(Logger *logger, const char *message) {
    if (logger->count < BLACKLIST_SIZE) {
        logger->messages[logger->count++] = strdup(message);
    } else {
        free(logger->messages[0]);
        for (int i = 1; i < BLACKLIST_SIZE; i++) {
            logger->messages[i - 1] = logger->messages[i];
        }
        logger->messages[BLACKLIST_SIZE - 1] = strdup(message);
    }
}

// Print all logged messages
void logger_print(Logger *logger) {
    printf("Logged Spam Messages:\n");
    for (int i = 0; i < logger->count; i++) {
        printf("- %s\n", logger->messages[i]);
    }
}

// Clear the logger
void logger_clear(Logger *logger) {
    for (int i = 0; i < logger->count; i++) {
        free(logger->messages[i]);
    }
    logger->count = 0;
}

// Function to check if a message is spam
bool is_spam(const char *message, const char *blacklist[]) {
    for (int i = 0; i < BLACKLIST_SIZE; i++) {
        if (blacklist[i] != NULL && strstr(message, blacklist[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Normalize the message to count words effectively
void normalize_message(char *message) {
    for (int i = 0; message[i]; i++) {
        message[i] = tolower(message[i]);
    }
}

// Main spam detection system
int main() {
    // Create a blacklist of keywords
    const char *blacklist[BLACKLIST_SIZE] = {
        "discount", "free", "win", "winner", "money",
        "click here", "subscribe", "offer", "prize", "cash"
    };

    char line[MAX_LINE_LENGTH];
    Logger logger = { .count = 0 };
    int spamCount = 0;

    printf("Welcome to the Futuristic Spam Detection System!\n");
    printf("===============================================\n");
    printf("Please enter messages (type 'EXIT' to stop):\n");

    while (1) {
        // Read user input
        printf("> ");
        fgets(line, sizeof(line), stdin);
        line[strcspn(line, "\n")] = 0; // Remove trailing newline

        // Exit condition
        if (strcmp(line, "EXIT") == 0) {
            break;
        }

        // Normalize message for accurate comparison
        char normalized[MAX_LINE_LENGTH];
        strcpy(normalized, line);
        normalize_message(normalized);

        // Check if the message is spam
        if (is_spam(normalized, blacklist)) {
            spamCount++;
            logger_add(&logger, line);
            printf("Alert: Your message is classified as spam!\n");
        } else {
            printf("Your message is safe.\n");
        }

        // If spamCount exceeds threshold
        if (spamCount >= THRESHOLD) {
            printf("Warning: Too many spam messages detected!\n");
            printf("Clearing spam log...\n");
            logger_clear(&logger);
            spamCount = 0;  // Reset spam counter
        }
    }

    // Print all logged spam messages before exiting
    logger_print(&logger);
    logger_clear(&logger);
    
    printf("Thank you for using the Futuristic Spam Detection System.\n");
    return 0;
}