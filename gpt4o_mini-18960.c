//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 512
#define SPAM_THRESHOLD 5

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    int spamScore;
} Message;

int calculateSpamScore(const char *message);
void analyzeMessages(Message *messages, int count);
void displayResults(Message *messages, int count);

int main() {
    int messageCount = 0;
    Message messages[100];

    printf("Welcome to Sherlock Holmes' Spam Detection System!\n");
    printf("Please enter up to 100 messages (type 'exit' to finish entering):\n");

    while (messageCount < 100) {
        printf("Enter message %d: ", messageCount + 1);
        fgets(messages[messageCount].message, MAX_MESSAGE_LENGTH, stdin);

        // Remove newline character from the end if it exists
        messages[messageCount].message[strcspn(messages[messageCount].message, "\n")] = 0;

        if (strcmp(messages[messageCount].message, "exit") == 0) {
            break; // Exit the loop if user types 'exit'
        }

        messages[messageCount].spamScore = calculateSpamScore(messages[messageCount].message);
        messageCount++;
    }

    analyzeMessages(messages, messageCount);
    displayResults(messages, messageCount);

    return 0;
}

int calculateSpamScore(const char *message) {
    int score = 0;

    // Convert the message to lowercase to make comparison case-insensitive
    char lowerMessage[MAX_MESSAGE_LENGTH];
    for (int i = 0; message[i]; i++) {
        lowerMessage[i] = tolower(message[i]);
    }

    lowerMessage[strlen(message)] = '\0'; // Null-terminate the string

    // Check for common spam words
    const char *spamWords[] = {"free", "money", "win", "prize", "click", "buy", "offer", "discount", "act now", "call now"};
    const int spamWordsCount = sizeof(spamWords) / sizeof(spamWords[0]);

    for (int i = 0; i < spamWordsCount; i++) {
        if (strstr(lowerMessage, spamWords[i]) != NULL) {
            score++;
        }
    }

    return score;
}

void analyzeMessages(Message *messages, int count) {
    for (int i = 0; i < count; i++) {
        if (messages[i].spamScore >= SPAM_THRESHOLD) {
            printf("Message %d is flagged as SPAM! Score: %d\n", i + 1, messages[i].spamScore);
        } else {
            printf("Message %d is deemed safe. Score: %d\n", i + 1, messages[i].spamScore);
        }
    }
}

void displayResults(Message *messages, int count) {
    printf("\n--- Spam Detection Summary ---\n");
    for (int i = 0; i < count; i++) {
        printf("Message %d: [Score: %d] -> %s\n", i + 1, messages[i].spamScore, messages[i].message);
    }
    printf("--- End of Summary ---\n");
}