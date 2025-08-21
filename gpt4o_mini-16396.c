//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 5

void printArt() {
    printf(" \n");
    printf("   ******************************************  \n");
    printf("   *                 SPAM  DETECTOR         *  \n");
    printf("   *          An Artistic Approach to Code  *  \n");
    printf("   *                                        *  \n");
    printf("   ******************************************  \n");
    printf("               - By Your Creative Friend -   \n");
    printf(" \n");
}

bool isSpamMessage(const char message[], const char spamKeywords[][MAX_LENGTH], int keywordCount) {
    for (int i = 0; i < keywordCount; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return true; // Found a spam keyword
        }
    }
    return false; // No spam keywords found
}

void collectMessages(char messages[][MAX_LENGTH], int *messageCount) {
    char input[MAX_LENGTH];

    printf("Please enter messages (Type 'exit' to finish):\n");
    while (*messageCount < MAX_MESSAGES) {
        printf("Message %d: ", *messageCount + 1);
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit when user types 'exit'
        }

        strcpy(messages[*messageCount], input);
        (*messageCount)++;
    }
}

void analyzeMessages(char messages[][MAX_LENGTH], int messageCount, const char spamKeywords[][MAX_LENGTH], int keywordCount) {
    printf("\nAnalyzing messages...\n");
    for (int i = 0; i < messageCount; i++) {
        if (isSpamMessage(messages[i], spamKeywords, keywordCount)) {
            printf("Message %d: [SPAM] %s \n", i + 1, messages[i]);
        } else {
            printf("Message %d: [NOT SPAM] %s \n", i + 1, messages[i]);
        }
    }
}

int main() {
    printArt();

    char messages[MAX_MESSAGES][MAX_LENGTH];
    int messageCount = 0;

    const char spamKeywords[SPAM_KEYWORDS][MAX_LENGTH] = {
        "free money",
        "click here",
        "subscribe now",
        "limited time offer",
        "win a prize"
    };

    collectMessages(messages, &messageCount);
    analyzeMessages(messages, messageCount, spamKeywords, SPAM_KEYWORDS);

    printf("\nThank you for using the SPAM Detector! Stay Safe!\n");
    return 0;
}