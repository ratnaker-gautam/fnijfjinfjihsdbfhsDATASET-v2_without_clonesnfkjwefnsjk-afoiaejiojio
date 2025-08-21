//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256
#define SPAM_KEYWORDS 5

// Define the structure for messages
typedef struct {
    char content[MESSAGE_LENGTH];
} Message;

// Function declarations
void captureMessages(Message messages[], int *count);
bool isSpam(const Message *msg);
void displayMessages(const Message messages[], int count, bool filterSpam);
void printSpamReport(const Message messages[], int count);

char *spamKeywords[SPAM_KEYWORDS] = {
    "win a free",
    "click here",
    "urgent",
    "act now",
    "limited time offer"
};

int main() {
    Message messages[MAX_MESSAGES];
    int messageCount = 0;

    // Capturing messages
    captureMessages(messages, &messageCount);

    // Display messages and spam report
    printf("\nCaptured Messages:\n");
    displayMessages(messages, messageCount, false);

    printf("\nFiltered Spam Messages:\n");
    displayMessages(messages, messageCount, true);

    printSpamReport(messages, messageCount);

    return 0;
}

// Function to capture messages from the user
void captureMessages(Message messages[], int *count) {
    printf("Enter messages (type 'exit' to stop):\n");
    while (*count < MAX_MESSAGES) {
        printf("Message %d: ", *count + 1);
        fgets(messages[*count].content, MESSAGE_LENGTH, stdin);

        // Remove newline character
        messages[*count].content[strcspn(messages[*count].content, "\n")] = '\0';

        // Stop if user types 'exit'
        if (strcmp(messages[*count].content, "exit") == 0) {
            break;
        }
        
        (*count)++;
    }
}

// Function to check if a message is spam
bool isSpam(const Message *msg) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strcasestr(msg->content, spamKeywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Function to display messages based on spam filter
void displayMessages(const Message messages[], int count, bool filterSpam) {
    for (int i = 0; i < count; i++) {
        if (filterSpam && isSpam(&messages[i])) {
            printf("Spam: %s\n", messages[i].content);
        } else if (!filterSpam) {
            printf("%d: %s\n", i + 1, messages[i].content);
        }
    }
}

// Function to print a report of spam messages
void printSpamReport(const Message messages[], int count) {
    int spamCount = 0;
    for (int i = 0; i < count; i++) {
        if (isSpam(&messages[i])) {
            spamCount++;
        }
    }

    printf("\nSpam Report:\n");
    printf("Total Messages: %d\n", count);
    printf("Spam Messages: %d\n", spamCount);
    printf("Non-Spam Messages: %d\n", count - spamCount);
}