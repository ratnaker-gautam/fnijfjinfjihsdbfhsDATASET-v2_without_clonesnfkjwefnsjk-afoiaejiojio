//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char message[MAX_LENGTH];
} Message;

typedef struct {
    Message messages[MAX_MESSAGES];
    int count;
} MessageLog;

// Function Prototypes
void initializeLog(MessageLog* log);
void addMessage(MessageLog* log, const char* msg);
int isSpam(const char* msg);
void reportSpamMessages(MessageLog* log);

int main() {
    MessageLog log;
    char input[MAX_LENGTH];
    initializeLog(&log);

    printf("Welcome to the Spam Detection System!\n");
    printf("Enter messages (Type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        addMessage(&log, input);
    }

    reportSpamMessages(&log);

    return 0;
}

void initializeLog(MessageLog* log) {
    log->count = 0;
}

void addMessage(MessageLog* log, const char* msg) {
    if (log->count < MAX_MESSAGES) {
        strncpy(log->messages[log->count].message, msg, MAX_LENGTH);
        log->messages[log->count].message[MAX_LENGTH - 1] = '\0'; // Ensure null termination
        log->count++;
    } else {
        printf("Message log is full!\n");
    }
}

int isSpam(const char* msg) {
    const char* spamKeywords[] = {
        "free", "win", "winner", "money", "urgent", "click here", "buy now", "limited time", 
        "offer", "act now", "call now", "unsecured", "insurance"
    };

    // Check for spam keywords
    for (int i = 0; i < sizeof(spamKeywords)/sizeof(spamKeywords[0]); i++) {
        if (strstr(msg, spamKeywords[i]) != NULL) {
            return 1; // Message is flagged as spam
        }
    }

    // Check for excessive length (more than 100 characters could be suspicious)
    if (strlen(msg) > 100) {
        return 1; // Message is flagged as spam based on length
    }

    // Check for repeated characters
    int repeatCount = 1;
    for (int i = 1; i < strlen(msg); i++) {
        if (msg[i] == msg[i - 1]) {
            repeatCount++;
            if (repeatCount > 5) { // More than 5 consecutive identical characters
                return 1; // Message is flagged as spam
            }
        } else {
            repeatCount = 1; // Reset count
        }
    }

    return 0; // Message is not spam
}

void reportSpamMessages(MessageLog* log) {
    printf("\nSpam Detection Results:\n");
    int spamCount = 0;

    for (int i = 0; i < log->count; i++) {
        if (isSpam(log->messages[i].message)) {
            printf("Spam Message %d: %s\n", i + 1, log->messages[i].message);
            spamCount++;
        }
    }

    if (spamCount == 0) {
        printf("No spam messages detected.\n");
    } else {
        printf("Total spam messages detected: %d\n", spamCount);
    }
}