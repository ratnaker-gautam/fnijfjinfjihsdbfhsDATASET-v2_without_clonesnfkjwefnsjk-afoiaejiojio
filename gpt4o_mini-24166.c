//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

const char *spamKeywords[] = {
    "free", "win", "winner", "money", "click", "buy now", "limited time", "offer",
    "urgent", "risk-free", "act now", "guarantee", "promo", "trial", "cash", NULL
};

void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isSpamMessage(const char *message) {
    char lowerMessage[MAX_LENGTH];
    strncpy(lowerMessage, message, MAX_LENGTH);
    toLower(lowerMessage);

    for (const char **keyword = spamKeywords; *keyword; ++keyword) {
        if (strstr(lowerMessage, *keyword) != NULL) {
            return 1; // Spam detected!
        }
    }
    return 0; // No spam found.
}

void displayMessage(const char *message, int isSpam) {
    if (isSpam) {
        printf("🚫 Spam Alert: %s\n", message);
    } else {
        printf("✅ Valid Message: %s\n", message);
    }
}

void processMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    printf("🎉 Processing %d messages!\n", count);
    for (int i = 0; i < count; i++) {
        int spamFlag = isSpamMessage(messages[i]);
        displayMessage(messages[i], spamFlag);
    }
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count = 0;

    printf("📨 Welcome to the Spam Detection System!\n");
    printf("🚀 Please enter your messages (Type 'exit' to finish):\n");

    while (count < MAX_MESSAGES) {
        printf("Message %d: ", count + 1);
        fgets(messages[count], MAX_LENGTH, stdin);
        
        // Remove the newline character from the input
        messages[count][strcspn(messages[count], "\n")] = 0;

        if (strcmp(messages[count], "exit") == 0) {
            break;
        }
        count++;
    }

    processMessages(messages, count);
    printf("🎊 Done processing messages! Thank you for using the system! 🎊\n");

    return 0;
}