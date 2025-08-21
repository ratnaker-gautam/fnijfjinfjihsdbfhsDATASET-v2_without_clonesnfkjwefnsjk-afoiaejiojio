//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_THRESHOLD 3

typedef struct {
    char text[MAX_LENGTH];
} Message;

typedef struct {
    Message messages[MAX_MESSAGES];
    int count;
} MessageList;

// Function to convert a string to lower case
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check for spam-related keywords
int isSpam(char *msg) {
    const char *spamKeywords[] = {
        "win", "free", "winner", "cash", "prize", "click", "urgent", "act now", "offer", "subscribe"
    };
    
    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        if (strstr(msg, spamKeywords[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

// Function to analyze the messages and determine spam count
void analyzeMessages(MessageList *list) {
    int spamCount = 0;

    for (int i = 0; i < list->count; i++) {
        // Convert message to lowercase for case-insensitive comparison
        char lowerMsg[MAX_LENGTH];
        strcpy(lowerMsg, list->messages[i].text);
        toLowerCase(lowerMsg);

        if (isSpam(lowerMsg)) {
            spamCount++;
            printf("Spam detected: %s\n", list->messages[i].text);
        }
    }

    if (spamCount >= SPAM_THRESHOLD) {
        printf("Alert! There are %d spam messages detected!\n", spamCount);
    } else if (spamCount > 0) {
        printf("Caution! Found some spam messages: Only %d.\n", spamCount);
    } else {
        printf("All messages are clean! No spam detected!\n");
    }
}

// Function to read messages from the user
void readMessages(MessageList *list) {
    printf("Enter the number of messages (max %d): ", MAX_MESSAGES);
    scanf("%d", &list->count);
    
    if (list->count > MAX_MESSAGES) {
        printf("Number exceeds maximum allowed messages! Adjusting to %d.\n", MAX_MESSAGES);
        list->count = MAX_MESSAGES;
    }
    
    getchar(); // Clear the newline character from input buffer
    for (int i = 0; i < list->count; i++) {
        printf("Enter message %d: ", (i + 1));
        fgets(list->messages[i].text, MAX_LENGTH, stdin);
        list->messages[i].text[strcspn(list->messages[i].text, "\n")] = 0; // Remove the newline character
    }
}

int main() {
    MessageList messageList;
    messageList.count = 0;

    printf("🌟 Welcome to the C Spam Detection System! 🌟\n\n");

    readMessages(&messageList);
    analyzeMessages(&messageList);

    printf("\n🎉 Thanks for using the C Spam Detection System! Have a great day! 🎉\n");
    return 0;
}