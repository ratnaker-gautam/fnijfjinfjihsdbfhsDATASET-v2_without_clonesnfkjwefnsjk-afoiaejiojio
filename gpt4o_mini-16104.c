//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256
#define SPAM_THRESHOLD 5

typedef struct {
    char messages[MAX_MESSAGES][MESSAGE_LENGTH];
    int count;
} MessageLog;

void addMessage(MessageLog *log, const char *message) {
    if (log->count < MAX_MESSAGES) {
        strncpy(log->messages[log->count], message, MESSAGE_LENGTH - 1);
        log->messages[log->count][MESSAGE_LENGTH - 1] = '\0'; // Ensure null termination
        log->count++;
    } else {
        // Rotate the log by shifting messages down
        for (int i = 1; i < MAX_MESSAGES; i++) {
            strncpy(log->messages[i - 1], log->messages[i], MESSAGE_LENGTH);
        }
        strncpy(log->messages[MAX_MESSAGES - 1], message, MESSAGE_LENGTH - 1);
        log->messages[MAX_MESSAGES - 1][MESSAGE_LENGTH - 1] = '\0'; // Ensure null termination
    }
}

int isSpam(const MessageLog *log, const char *message) {
    int spamCount = 0;
    for (int i = 0; i < log->count; i++) {
        if (strcasecmp(log->messages[i], message) == 0) {
            spamCount++;
        }
    }
    return spamCount >= SPAM_THRESHOLD;
}

void printSpamReport(const MessageLog *log) {
    printf("Spam Report:\n");
    for (int i = 0; i < log->count; i++) {
        printf("%s\n", log->messages[i]);
    }
}

void processMessage(MessageLog *log, const char *message) {
    addMessage(log, message);

    if (isSpam(log, message)) {
        printf("ALERT: Spam detected! The message \"%s\" has been sent %d times.\n", message, SPAM_THRESHOLD);
        printSpamReport(log);
    } else {
        printf("Message received: \"%s\"\n", message);
    }
}

void printInstructions() {
    printf("Spam Detection System\n");
    printf("Enter messages (type 'exit' to quit):\n");
}

int main() {
    MessageLog log = { .count = 0 };
    char input[MESSAGE_LENGTH];

    printInstructions();

    while (1) {
        printf("> ");
        if (fgets(input, MESSAGE_LENGTH, stdin) == NULL) {
            break; // Handle end of input
        }

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcasecmp(input, "exit") == 0) {
            break; // Exit the loop
        }

        processMessage(&log, input);
    }

    printf("Exiting Spam Detection System. Goodbye!\n");
    return 0;
}