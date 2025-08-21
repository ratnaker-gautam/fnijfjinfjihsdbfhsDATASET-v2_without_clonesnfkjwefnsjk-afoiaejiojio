//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 500
#define THRESHOLD 5

typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count;
} MessageLog;

typedef struct {
    char keyword[50];
    int occurrences;
} KeywordCount;

// Function to initialize the message log
void initializeMessageLog(MessageLog *log) {
    log->count = 0;
}

// Function to add a message to the log
void addMessage(MessageLog *log, const char *message) {
    if (log->count < MAX_MESSAGES) {
        strncpy(log->messages[log->count], message, MAX_LENGTH);
        log->count++;
    } else {
        printf("Message log is full. Cannot add more messages.\n");
    }
}

// Function to convert a string to lower case
void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message is spam based on keyword frequency
int isSpam(MessageLog *log) {
    KeywordCount keywordCounts[THRESHOLD] = {{"spam", 0}, {"buy", 0}, {"free", 0}, {"click", 0}, {"win", 0}};
    
    // Count occurrences of keywords
    for (int i = 0; i < log->count; i++) {
        char message[MAX_LENGTH];
        strncpy(message, log->messages[i], MAX_LENGTH);
        toLower(message);

        for (int j = 0; j < THRESHOLD; j++) {
            if (strstr(message, keywordCounts[j].keyword) != NULL) {
                keywordCounts[j].occurrences++;
            }
        }
    }

    // Determine if it's spam
    for (int j = 0; j < THRESHOLD; j++) {
        if (keywordCounts[j].occurrences > 2) {
            return 1; // Spam detected
        }
    }
    
    return 0; // No spam detected
}

// Function to print the log of messages
void printMessages(MessageLog *log) {
    printf("Message Log:\n");
    for (int i = 0; i < log->count; i++) {
        printf("%d: %s\n", i + 1, log->messages[i]);
    }
}

int main() {
    MessageLog log;
    initializeMessageLog(&log);

    char userMessage[MAX_LENGTH];

    printf("Welcome to the Peaceful Spam Detection System!\n");
    printf("Please enter messages (type 'exit' to finish):\n");

    while (1) {
        printf("Enter message: ");
        fgets(userMessage, MAX_LENGTH, stdin);
        
        userMessage[strcspn(userMessage, "\n")] = '\0'; // Remove newline character

        if (strcmp(userMessage, "exit") == 0) {
            break;
        }
        
        addMessage(&log, userMessage);
    }

    printMessages(&log);

    if (isSpam(&log)) {
        printf("Warning: Spam detected in the messages. Please review.\n");
    } else {
        printf("No spam detected. All messages are peaceful.\n");
    }

    return 0;
}