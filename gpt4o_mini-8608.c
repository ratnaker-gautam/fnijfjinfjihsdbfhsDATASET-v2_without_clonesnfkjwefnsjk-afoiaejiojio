//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define SPAM_WORDS 6

const char *spamKeywords[SPAM_WORDS] = {
    "FREE",
    "WINNER",
    "CLICK HERE",
    "CASH",
    "LIMITED TIME",
    "ACT NOW"
};

int isSpam(char *message) {
    // Convert the message to uppercase for case-insensitive comparison
    char upperMessage[MAX_LENGTH];
    for (int i = 0; message[i]; i++) {
        upperMessage[i] = toupper(message[i]);
    }
    upperMessage[strlen(message)] = '\0'; // Null-terminate the string

    // Check for the presence of spam keywords
    for (int i = 0; i < SPAM_WORDS; i++) {
        if (strstr(upperMessage, spamKeywords[i]) != NULL) {
            return 1; // Return 1 if spam keyword is found
        }
    }
    return 0; // Return 0 if no keywords found
}

void logMessage(char *message, const char *status) {
    FILE *file = fopen("spam_log.txt", "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        exit(1);
    }
    fprintf(file, "[%s] %s\n", status, message);
    fclose(file);
}

void analyzeMessages() {
    char inputMessage[MAX_LENGTH];

    printf("Spam Detection System\n");
    printf("----------------------\n");
    while (1) {
        printf("Enter a message (type 'exit' to quit): ");
        fgets(inputMessage, MAX_LENGTH, stdin);
        
        // Remove the trailing newline character
        inputMessage[strcspn(inputMessage, "\n")] = 0;

        // Check for exit command
        if (strcmp(inputMessage, "exit") == 0) {
            break;
        }

        // Analyze the message for spam
        if (isSpam(inputMessage)) {
            printf("Spam Message Detected!\n");
            logMessage(inputMessage, "SPAM");
        } else {
            printf("Message is clean.\n");
            logMessage(inputMessage, "CLEAN");
        }
    }
    printf("Exiting Spam Detection System.\n");
}

int main() {
    analyzeMessages();
    return 0;
}