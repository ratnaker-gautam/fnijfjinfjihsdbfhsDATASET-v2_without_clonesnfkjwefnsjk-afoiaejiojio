//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: expert-level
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

void initializeLog(MessageLog *log) {
    log->count = 0;
}

void addMessage(MessageLog *log, const char *message) {
    if (log->count < MAX_MESSAGES) {
        strncpy(log->messages[log->count], message, MESSAGE_LENGTH);
        log->messages[log->count][MESSAGE_LENGTH - 1] = '\0'; // Ensure null-termination
        log->count++;
    } else {
        fprintf(stderr, "Message log is full.\n");
    }
}

int isSpam(const char *message) {
    // Check for basic spam indicators
    int keywordCount = 0;
    const char *keywords[] = {"buy", "free", "click", "apply", "win", "now"};

    // Convert message to lowercase for case insensitive comparison
    char lowercaseMessage[MESSAGE_LENGTH];
    for (int i = 0; message[i]; i++) {
        lowercaseMessage[i] = tolower(message[i]);
    }
    lowercaseMessage[strlen(message)] = '\0';

    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strstr(lowercaseMessage, keywords[i]) != NULL) {
            keywordCount++;
        }
    }
    
    return (keywordCount >= SPAM_THRESHOLD);
}

void detectSpamMessages(MessageLog *log) {
    int spamCount = 0;

    for (int i = 0; i < log->count; i++) {
        if (isSpam(log->messages[i])) {
            printf("Spam Detected: %s\n", log->messages[i]);
            spamCount++;
        }
    }

    if (spamCount == 0) {
        printf("No spam messages detected.\n");
    }
}

int main() {
    MessageLog log;
    initializeLog(&log);

    printf("Enter messages (type 'exit' to stop):\n");

    char input[MESSAGE_LENGTH];
    while (1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        addMessage(&log, input);
    }

    detectSpamMessages(&log);

    printf("Exiting Spam Detection System.\n");
    return 0;
}