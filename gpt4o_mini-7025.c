//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 5

// A simple struct to hold a message
typedef struct {
    char content[MAX_LENGTH];
    int isSpam;
} Message;

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message contains spam keywords
int containsSpam(const char *message) {
    const char *spamKeywords[SPAM_KEYWORDS] = {
        "limited time offer",
        "free trial",
        "click here",
        "winner",
        "buy now"
    };
    
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1;  // Found a spam keyword
        }
    }
    return 0;  // No spam keyword found
}

// Function to process and categorize the messages
void processMessages(Message messages[], int count) {
    printf("\n---- Processing Messages ----\n");
    for (int i = 0; i < count; i++) {
        messages[i].isSpam = containsSpam(messages[i].content);
        if (messages[i].isSpam) {
            printf("\033[31m[SPAM] %s\033[0m\n", messages[i].content); // Red text for spam
        } else {
            printf("\033[32m[SAFE] %s\033[0m\n", messages[i].content); // Green text for safe
        }
    }
}

// Main function
int main() {
    Message messages[MAX_MESSAGES];
    int count = 0;

    printf("\033[1;36mWelcome to the Neon Spam Detection System\033[0m\n");
    printf("\033[1;34mEnter your messages (type 'exit' to quit)\n\033[0m");

    while (count < MAX_MESSAGES) {
        printf("\n> ");
        fgets(messages[count].content, sizeof(messages[count].content), stdin);
        
        // Remove newline character
        messages[count].content[strcspn(messages[count].content, "\n")] = 0; 

        // Exit condition
        if (strcmp(messages[count].content, "exit") == 0) {
            break;
        }

        // Convert to lowercase for uniform keyword checking
        toLowerCase(messages[count].content);
        count++;
    }

    // Process the collected messages
    processMessages(messages, count);

    printf("\n\033[1;33mThanks for using the Neon Spam Detection System. Until next time!\033[0m\n");
    return 0;
}