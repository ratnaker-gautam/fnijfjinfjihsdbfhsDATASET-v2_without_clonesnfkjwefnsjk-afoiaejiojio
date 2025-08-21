//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count;
} MessageList;

void initMessageList(MessageList *list) {
    list->count = 0;
}

int isSpam(const char *message) {
    // Define spam keywords
    const char *spamKeywords[] = {
        "win", "congratulations", "free", "click here", "urgent",
        "money", "prize", "exclusive", "offer", "buy now"
    };
    const int keywordsCount = sizeof(spamKeywords) / sizeof(spamKeywords[0]);
    
    // Check for spam keywords in a message
    for (int i = 0; i < keywordsCount; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // It's a spam message
        }
    }
    
    return 0; // Not a spam message
}

void addMessage(MessageList *list, const char *message) {
    if (list->count < MAX_MESSAGES) {
        strncpy(list->messages[list->count], message, MAX_LENGTH - 1);
        list->messages[list->count][MAX_LENGTH - 1] = '\0'; // Ensure null-termination
        list->count++;
    } else {
        printf("Message list is full. Unable to add new message.\n");
    }
}

void checkForSpam(MessageList *list) {
    printf("\nSpam Detection Results:\n");
    for (int i = 0; i < list->count; i++) {
        if (isSpam(list->messages[i])) {
            printf("Message %d: [SPAM] %s\n", i + 1, list->messages[i]);
        } else {
            printf("Message %d: [NOT SPAM] %s\n", i + 1, list->messages[i]);
        }
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    MessageList messages;
    initMessageList(&messages);
    
    char input[MAX_LENGTH];

    printf("Welcome to the Spam Detection System!\n");
    printf("Enter messages (type 'exit' to finish):\n");
    
    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        addMessage(&messages, input);
    }
    
    checkForSpam(&messages);
    
    return 0;
}