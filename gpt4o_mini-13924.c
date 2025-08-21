//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 1024

// Predefined spam keywords
const char *spam_keywords[] = {
    "win", "winner", "free", "cash", "urgent", "call now",
    "offer", "limited time", "click here", "subscribe", "buy now",
    "order now", "risk free", "guaranteed", "bonus", "100% free"
};

// Function declarations
bool is_spam(const char *message);
void get_input_messages(char messages[MAX_MESSAGES][MAX_LENGTH], int *count);
void analyze_messages(char messages[MAX_MESSAGES][MAX_LENGTH], int count);

// Main function
int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count = 0;

    printf("Welcome to the Spam Detection System!\n");
    printf("Enter messages (type 'exit' to finish):\n");
    
    get_input_messages(messages, &count);
    analyze_messages(messages, count);

    return 0;
}

// Function to gather input messages
void get_input_messages(char messages[MAX_MESSAGES][MAX_LENGTH], int *count) {
    while (*count < MAX_MESSAGES) {
        printf("Message %d: ", *count + 1);
        fgets(messages[*count], MAX_LENGTH, stdin);
        
        // Remove trailing newline character
        size_t len = strlen(messages[*count]);
        if (len > 0 && messages[*count][len - 1] == '\n') {
            messages[*count][len - 1] = '\0';
        }
        
        // Stop input if user types 'exit'
        if (strcmp(messages[*count], "exit") == 0) {
            break;
        }
        (*count)++;
    }
}

// Function to analyze the messages for spam
void analyze_messages(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        if (is_spam(messages[i])) {
            printf("Message %d: SPAM detected!\n", i + 1);
        } else {
            printf("Message %d: Not spam.\n", i + 1);
        }
    }
}

// Function to check if a message is spam based on keywords
bool is_spam(const char *message) {
    for (size_t i = 0; i < sizeof(spam_keywords) / sizeof(spam_keywords[0]); i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}