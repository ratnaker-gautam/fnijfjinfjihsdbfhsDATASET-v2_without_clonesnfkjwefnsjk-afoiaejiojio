//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#define MAX_MESSAGE_LENGTH 512
#define SPAM_KEYWORDS_COUNT 5
#define TRUE 1
#define FALSE 0

// Struct to hold spam detection keywords
typedef struct {
    char *keywords[SPAM_KEYWORDS_COUNT];
} SpamKeywords;

// Function to initialize spam keywords
void initializeSpamKeywords(SpamKeywords *spamKeywords) {
    spamKeywords->keywords[0] = "free";
    spamKeywords->keywords[1] = "win";
    spamKeywords->keywords[2] = "offer";
    spamKeywords->keywords[3] = "click";
    spamKeywords->keywords[4] = "buy now";
}

// Function to check if a message is spam
int isSpam(const char *message, SpamKeywords *spamKeywords) {
    for (int i = 0; i < SPAM_KEYWORDS_COUNT; i++) {
        if (strstr(message, spamKeywords->keywords[i]) != NULL) {
            return TRUE; // Spam detected
        }
    }
    return FALSE; // No spam detected
}

// Function to log messages
void logMessage(const char *message, int isSpam) {
    FILE *logFile = fopen("spam_log.txt", "a");
    if (logFile == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    fprintf(logFile, "Message: '%s' | Status: %s\n", message, isSpam ? "SPAM" : "NOT SPAM");
    fclose(logFile);
}

// Function to clean input message from the user
void cleanInput(char *input) {
    char *newline = strchr(input, '\n');
    if (newline != NULL) {
        *newline = '\0'; // Remove the newline character
    }
}

// Main spam detection system
int main() {
    SpamKeywords spamKeywords;
    initializeSpamKeywords(&spamKeywords);

    char message[MAX_MESSAGE_LENGTH];
    printf("Welcome to the C Spam Detection System!\n");
    printf("Enter messages (Type 'exit' to quit):\n");

    while (TRUE) {
        printf("Input message: ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        cleanInput(message);

        if (strcmp(message, "exit") == 0) {
            printf("Exiting the spam detection system. Goodbye!\n");
            break;
        }

        int detectedSpam = isSpam(message, &spamKeywords);
        logMessage(message, detectedSpam);
        printf("This message is %s\n\n", detectedSpam ? "SPAM" : "NOT SPAM");
    }

    return 0;
}