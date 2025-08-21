//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

const char *spamKeywords[] = {
    "free",
    "click here",
    "win money",
    "urgent",
    "buy now",
    "subscribe",
    "limited time offer",
    "winner",
    "money-back",
    "discount"
};

bool isSpam(const char *message) {
    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

void processMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int messageCount) {
    printf("\nProcessing Messages...\n");
    for (int i = 0; i < messageCount; i++) {
        if (isSpam(messages[i])) {
            printf("[SPAM] %s\n", messages[i]);
        } else {
            printf("[SAFE] %s\n", messages[i]);
        }
    }
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int messageCount = 0;

    printf("Welcome to the Spam Detection System!\n");
    printf("You can enter up to %d messages. Type 'exit' to finish.\n", MAX_MESSAGES);

    while (messageCount < MAX_MESSAGES) {
        printf("Enter message %d: ", messageCount + 1);
        fgets(messages[messageCount], MAX_LENGTH, stdin);
        messages[messageCount][strcspn(messages[messageCount], "\n")] = 0; // Remove the newline character

        if (strcmp(messages[messageCount], "exit") == 0) {
            break;
        }
        messageCount++;
    }

    // Process the collected messages to check for spam
    processMessages(messages, messageCount);

    printf("Thank you for using the Spam Detection System!\n");
    return 0;
}