//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 512
#define SPAM_THRESHOLD 5

// Structure to hold message data
typedef struct {
    char text[MAX_LENGTH];
    int spamScore;
} Message;

// Function prototypes
void recordMessage(Message* messages, int* count);
void displayMessages(Message* messages, int count);
void detectSpam(Message* messages, int count);
int computeSpamScore(const char* message);

int main() {
    Message messages[MAX_MESSAGES];
    int messageCount = 0;
    
    while (messageCount < MAX_MESSAGES) {
        recordMessage(messages, &messageCount);
        if (messageCount >= 1) {
            displayMessages(messages, messageCount);
            detectSpam(messages, messageCount);
        }
    }

    return 0;
}

void recordMessage(Message* messages, int* count) {
    printf("Enter your message (or type 'exit' to quit): ");
    fgets(messages[*count].text, MAX_LENGTH, stdin);
    messages[*count].text[strcspn(messages[*count].text, "\n")] = 0; // Remove newline

    if (strcmp(messages[*count].text, "exit") == 0) {
        return;
    }

    messages[*count].spamScore = computeSpamScore(messages[*count].text);
    (*count)++;
}

int computeSpamScore(const char* message) {
    // Simple spam scoring based on predefined keywords
    int score = 0;
    const char* spamKeywords[] = {
        "free", "win", "winner", "cash", "credit", "money", "urgent", "prize", "buy now", "click here"
    };
    int keywordCount = sizeof(spamKeywords) / sizeof(spamKeywords[0]);

    for (int i = 0; i < keywordCount; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            score++;
        }
    }
    return score;
}

void displayMessages(Message* messages, int count) {
    printf("\n--- Messages ---\n");
    for (int i = 0; i < count; i++) {
        printf("Message %d: %s (Spam Score: %d)\n", i + 1, messages[i].text, messages[i].spamScore);
    }
    printf("----------------\n");
}

void detectSpam(Message* messages, int count) {
    printf("\n--- Spam Detection ---\n");
    for (int i = 0; i < count; i++) {
        if (messages[i].spamScore >= SPAM_THRESHOLD) {
            printf("ALERT: Message %d is considered SPAM: %s\n", i + 1, messages[i].text);
        }
    }
    printf("---------------------\n");
}