//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 5

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message is spam based on keywords
int isSpam(const char *message, const char *spamKeywords[]) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // Message is spam
        }
    }
    return 0; // Message is not spam
}

// Main function
int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    const char *spamKeywords[SPAM_KEYWORDS] = {
        "win", "free", "winner", "money", "click here"
    };
    int messageCount = 0;

    printf("Enter messages (type 'exit' to finish):\n");

    while (messageCount < MAX_MESSAGES) {
        printf("Message %d: ", messageCount + 1);
        fgets(messages[messageCount], MAX_LENGTH, stdin);
        
        // Remove newline character from end of input
        messages[messageCount][strcspn(messages[messageCount], "\n")] = 0;

        // Break loop if user types "exit"
        if (strcmp(messages[messageCount], "exit") == 0) {
            break;
        }

        // Convert message to lowercase for comparison
        char lowercaseMessage[MAX_LENGTH];
        strcpy(lowercaseMessage, messages[messageCount]);
        toLowerCase(lowercaseMessage);

        // Check for spam
        if (isSpam(lowercaseMessage, spamKeywords)) {
            printf("Message %d is categorized as: SPAM\n", messageCount + 1);
        } else {
            printf("Message %d is categorized as: NOT SPAM\n", messageCount + 1);
        }

        messageCount++;
    }

    printf("\nTotal Messages Processed: %d\n", messageCount);

    return 0;
}