//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define MAX_KEYWORDS 10

// Define the structure to hold spam keywords
typedef struct {
    char keywords[MAX_KEYWORDS][MAX_LENGTH];
    int count;
} SpamKeywords;

// Function to initialize spam keywords
void initializeKeywords(SpamKeywords *spamKeywords) {
    strcpy(spamKeywords->keywords[0], "win");
    strcpy(spamKeywords->keywords[1], "free");
    strcpy(spamKeywords->keywords[2], "money");
    strcpy(spamKeywords->keywords[3], "click here");
    strcpy(spamKeywords->keywords[4], "buy now");
    strcpy(spamKeywords->keywords[5], "limited offer");
    strcpy(spamKeywords->keywords[6], "urgent");
    strcpy(spamKeywords->keywords[7], "rich");
    strcpy(spamKeywords->keywords[8], "prize");
    strcpy(spamKeywords->keywords[9], "exclusive");
    spamKeywords->count = 10;
}

// Function to check if a message contains any spam keywords
int isSpamMessage(SpamKeywords *spamKeywords, const char *message) {
    for (int i = 0; i < spamKeywords->count; i++) {
        if (strstr(message, spamKeywords->keywords[i]) != NULL) {
            return 1; // Spam detected!
        }
    }
    return 0; // No spam here!
}

// Function to read messages from the user
void readMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int *messageCount) {
    printf("Enter messages (type 'exit' to stop):\n");
    while (*messageCount < MAX_MESSAGES) {
        printf("Message %d: ", *messageCount + 1);
        fgets(messages[*messageCount], MAX_LENGTH, stdin);
        messages[*messageCount][strcspn(messages[*messageCount], "\n")] = 0; // Remove newline

        if (strcmp(messages[*messageCount], "exit") == 0) {
            break; // Stop reading messages
        }
        (*messageCount)++;
    }
}

// Function to display messages with spam alerts
void displayMessagesWithSpamAlert(char messages[MAX_MESSAGES][MAX_LENGTH], int messageCount, SpamKeywords *spamKeywords) {
    printf("\nAnalyzing messages...\n");
    for (int i = 0; i < messageCount; i++) {
        printf("Message %d: %s ", i + 1, messages[i]);
        if (isSpamMessage(spamKeywords, messages[i])) {
            printf("[WARNING: This message may be SPAM!]");
        } else {
            printf("[This message seems safe.]");
        }
        printf("\n");
    }
}

int main() {
    printf("🚨 SHOCKING SPAM DETECTOR ACTIVATED! 🚨\n");

    SpamKeywords spamKeywords;
    initializeKeywords(&spamKeywords);

    char messages[MAX_MESSAGES][MAX_LENGTH];
    int messageCount = 0;

    readMessages(messages, &messageCount);
    
    if (messageCount > 0) {
        displayMessagesWithSpamAlert(messages, messageCount, &spamKeywords);
    } else {
        printf("😱 No messages to analyze! Please input one!\n");
    }

    printf("😊 Thank you for using the SHOCKING SPAM DETECTOR! Stay safe! 🌟\n");
    return 0;
}