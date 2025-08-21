//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256
#define SPAM_THRESHOLD 5

typedef struct {
    char message[MAX_LENGTH];
    int spamScore;
} Message;

void initMessages(Message *messages) {
    for (int i = 0; i < MAX_LINES; i++) {
        strcpy(messages[i].message, "");
        messages[i].spamScore = 0;
    }
}

int calculateSpamScore(const char *message) {
    int score = 0;
    // Check for common spam indicators
    if (strstr(message, "free") != NULL) score++;
    if (strstr(message, "winner") != NULL) score++;
    if (strstr(message, "urgent") != NULL) score++;
    if (strstr(message, "call now") != NULL) score++;
    if (strstr(message, "limited time") != NULL) score++;

    // Check for excessive punctuation
    if (strchr(message, '!') != NULL) score += 2;
    if (strchr(message, '$') != NULL) score += 2;
    
    // Count the number of repeated characters
    int repeatCount = 0;
    for (int i = 0; message[i] != '\0'; i++) {
        if (i > 0 && message[i] == message[i - 1]) {
            repeatCount++;
        }
    }
    score += repeatCount;

    return score;
}

void detectSpamMessages(Message *messages, int lineCount) {
    for (int i = 0; i < lineCount; i++) {
        messages[i].spamScore = calculateSpamScore(messages[i].message);

        if (messages[i].spamScore > SPAM_THRESHOLD) {
            printf("Spam Detected: \"%s\" | Spam Score: %d\n", messages[i].message, messages[i].spamScore);
        } else {
            printf("This message seems fine: \"%s\" | Spam Score: %d\n", messages[i].message, messages[i].spamScore);
        }
    }
}

int main() {
    Message messages[MAX_LINES];
    initMessages(messages);

    // Read messages
    printf("Welcome to the Spam Detection System! 🎉\n");
    printf("Please enter your messages. Type 'END' on a new line to finish.\n");

    int lineCount = 0;
    while (lineCount < MAX_LINES) {
        printf("Enter message %d: ", lineCount + 1);
        fgets(messages[lineCount].message, MAX_LENGTH, stdin);

        // Remove newline character from the message
        messages[lineCount].message[strcspn(messages[lineCount].message, "\n")] = 0;

        if (strcmp(messages[lineCount].message, "END") == 0) {
            break;
        }

        lineCount++;
    }

    // Detect spam messages
    printf("\nAnalyzing messages...\n");
    detectSpamMessages(messages, lineCount);

    printf("Thank you for using the Spam Detection System! Have a great day! 🌟\n");
    return 0;
}