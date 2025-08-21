//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_MESSAGE_LENGTH 256
#define MAX_KEYWORDS 10

const char *spamKeywords[MAX_KEYWORDS] = {
    "free",
    "win",
    "winner",
    "prize",
    "cash",
    "urgent",
    "click",
    "offer",
    "buy now",
    "limited time"
};

int isSpam(const char *message) {
    for (int i = 0; i < MAX_KEYWORDS; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // Found a spam keyword
        }
    }
    return 0; // No spam keywords found
}

void classifyMessages(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        return;
    }

    char messages[MAX_MESSAGES][MAX_MESSAGE_LENGTH];
    int messageCount = 0;

    while (fgets(messages[messageCount], MAX_MESSAGE_LENGTH, file) != NULL) {
        if (messageCount >= MAX_MESSAGES) {
            printf("Warning: Maximum message limit reached.\n");
            break;
        }
        // Remove the newline character at the end of the message
        messages[messageCount][strcspn(messages[messageCount], "\n")] = 0;
        messageCount++;
    }
    fclose(file);

    for (int i = 0; i < messageCount; i++) {
        if (isSpam(messages[i])) {
            printf("Message %d: SPAM -> %s\n", i + 1, messages[i]);
        } else {
            printf("Message %d: NOT SPAM -> %s\n", i + 1, messages[i]);
        }
    }
}

int main() {
    const char *filename = "messages.txt";

    classifyMessages(filename);

    return 0;
}