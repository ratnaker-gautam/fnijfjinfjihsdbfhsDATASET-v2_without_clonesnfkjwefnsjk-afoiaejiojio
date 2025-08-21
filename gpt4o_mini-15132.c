//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_THRESHOLD 5

// Function prototypes
void toLowerCase(char *str);
int isSpamMessage(char *message);
void detectSpam(char messages[MAX_MESSAGES][MAX_LENGTH], int count);
void getMessageInput(char messages[MAX_MESSAGES][MAX_LENGTH], int *count);
void analyzeResults(int spamCount, int totalMessages);

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count = 0;

    getMessageInput(messages, &count);
    detectSpam(messages, count);

    return 0;
}

void getMessageInput(char messages[MAX_MESSAGES][MAX_LENGTH], int *count) {
    printf("Enter messages (type 'exit' to stop):\n");
    while (*count < MAX_MESSAGES) {
        fgets(messages[*count], MAX_LENGTH, stdin);
        messages[*count][strcspn(messages[*count], "\n")] = '\0';  // Remove newline character

        if (strcmp(messages[*count], "exit") == 0) {
            break;
        }
        (*count)++;
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isSpamMessage(char *message) {
    char *spamKeywords[] = {"free", "win", "prize", "click here", "buy now", "limited", "offer", "urgent"};
    int spamCount = 0;

    toLowerCase(message);
    
    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            spamCount++;
        }
    }

    return spamCount >= SPAM_THRESHOLD;
}

void detectSpam(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    int spamCount = 0;

    for (int i = 0; i < count; i++) {
        if (isSpamMessage(messages[i])) {
            printf("Spam Detected: %s\n", messages[i]);
            spamCount++;
        }
    }

    analyzeResults(spamCount, count);
}

void analyzeResults(int spamCount, int totalMessages) {
    if (totalMessages == 0) {
        printf("No messages to analyze.\n");
        return;
    }

    printf("\n---- Spam Analysis Report ----\n");
    printf("Total Messages: %d\n", totalMessages);
    printf("Detected Spam Messages: %d\n", spamCount);
    printf("Percentage of Spam: %.2f%%\n", (float)spamCount / totalMessages * 100);
    
    if (spamCount > 0) {
        printf("Warning: Potential spam detected! Please review the spam messages.\n");
    } else {
        printf("No spam messages detected. Good job!\n");
    }
    
    printf("------------------------------\n");
}