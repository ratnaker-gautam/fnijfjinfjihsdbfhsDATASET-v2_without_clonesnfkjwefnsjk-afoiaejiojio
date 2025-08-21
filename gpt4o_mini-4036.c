//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char sender[50];
    char message[MAX_MESSAGE_LENGTH];
} ChatMessage;

typedef struct {
    ChatMessage messages[MAX_MESSAGES];
    int count;
} ChatLog;

void addMessage(ChatLog* chatLog, const char* sender, const char* message) {
    if (chatLog->count < MAX_MESSAGES) {
        strncpy(chatLog->messages[chatLog->count].sender, sender, sizeof(chatLog->messages[chatLog->count].sender) - 1);
        strncpy(chatLog->messages[chatLog->count].message, message, sizeof(chatLog->messages[chatLog->count].message) - 1);
        chatLog->count++;
    } else {
        printf("Chat log is full!\n");
    }
}

int isSpam(const char* message) {
    // A simple spam detection method using keyword checking
    const char* spamKeywords[] = {
        "win", "free", "click here", "subscribe", "100% free", "buy now", "limited time",
        "winner", "cash", "prize", "guaranteed", "offer", "money", "best price"
    };
    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // It's spam!
        }
    }
    return 0; // Not spam
}

void checkChatLogForSpam(ChatLog* chatLog) {
    printf("Checking for spam messages...\n");
    for (int i = 0; i < chatLog->count; i++) {
        if (isSpam(chatLog->messages[i].message)) {
            printf("Spam detected from %s: %s\n", chatLog->messages[i].sender, chatLog->messages[i].message);
        } else {
            printf("Message from %s: %s (not spam)\n", chatLog->messages[i].sender, chatLog->messages[i].message);
        }
    }
}

int main() {
    ChatLog chatLog;
    chatLog.count = 0;

    // Simulated chat messages
    addMessage(&chatLog, "Alice", "Win a free iPhone by clicking here!");
    addMessage(&chatLog, "Bob", "Hello, how are you doing?");
    addMessage(&chatLog, "Charlie", "Congratulations! You are a winner!");
    addMessage(&chatLog, "David", "This is just a friendly message.");
    addMessage(&chatLog, "Eve", "Limited time offer for our premium users.");

    // Check the chat log for spam messages
    checkChatLogForSpam(&chatLog);

    return 0;
}