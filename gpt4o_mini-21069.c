//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 512

typedef struct {
    char content[MAX_LENGTH];
} Message;

typedef struct {
    Message messages[MAX_MESSAGES];
    int count;
} MessageLog;

void initializeLog(MessageLog* log) {
    log->count = 0;
}

void addMessage(MessageLog* log, const char* message) {
    if (log->count < MAX_MESSAGES) {
        strncpy(log->messages[log->count].content, message, MAX_LENGTH);
        log->messages[log->count].content[MAX_LENGTH - 1] = '\0'; // Ensure null termination
        log->count++;
    } else {
        printf("Log is full! Cannot add more messages.\n");
    }
}

int isSpam(const char* message) {
    const char* spamKeywords[] = {
        "free", "win", "winner", "money",
        "cash", "urgent", "limited", "offer",
        "act now", "call now", "risk-free", "insurance"
    };
    int spamCount = 0;

    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            spamCount++;
        }
    }

    if (spamCount >= 3) {
        return 1; // Mark as spam
    }
    return 0; // Not spam
}

void displayMessageStatus(MessageLog* log) {
    printf("\nMessage Status:\n");
    for (int i = 0; i < log->count; i++) {
        printf("Message %d: %s\n", i + 1, log->messages[i].content);
        if (isSpam(log->messages[i].content)) {
            printf("  Status: Spam\n");
        } else {
            printf("  Status: Not Spam\n");
        }
    }
    printf("\n");
}

int main() {
    MessageLog log;
    char userInput[MAX_LENGTH];

    initializeLog(&log);

    printf("Welcome to the C Spam Detection System!\n");
    printf("Type your messages below (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(userInput, MAX_LENGTH, stdin);
        
        // Remove newline character
        userInput[strcspn(userInput, "\n")] = 0;

        if (strcmp(userInput, "exit") == 0) {
            break;
        }

        addMessage(&log, userInput);
        displayMessageStatus(&log);
    }

    printf("Exiting the Spam Detection System. Goodbye!\n");
    
    return 0;
}