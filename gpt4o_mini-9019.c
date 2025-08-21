//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 5

const char *spamKeywords[SPAM_KEYWORDS] = {
    "win", 
    "free", 
    "credit", 
    "click", 
    "subscribe"
};

typedef struct {
    char message[MAX_LENGTH];
    int isSpam;
} Message;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int containsSpamKeywords(const char *message) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // Found a spam keyword
        }
    }
    return 0; // No spam keyword found
}

void checkMessages(Message messages[], int count) {
    for (int i = 0; i < count; i++) {
        messages[i].isSpam = containsSpamKeywords(messages[i].message);
    }
}

void printResults(const Message messages[], int count) {
    printf("\n--- Spam Detection Results ---\n");
    for (int i = 0; i < count; i++) {
        printf("Message: '%s' - Status: %s\n", 
               messages[i].message, 
               messages[i].isSpam ? "SPAM" : "NOT SPAM");
    }
}

void readMessages(Message messages[], int *count) {
    char input[MAX_LENGTH];
    printf("Enter messages (type 'exit' to stop):\n");
    
    while (1) {
        printf("Message %d: ", *count + 1);
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit if user types 'exit'
        } else if (*count >= MAX_MESSAGES) {
            printf("Maximum number of messages reached.\n");
            break;
        }

        strcpy(messages[*count].message, input);
        toLowerCase(messages[*count].message);
        (*count)++;
    }
}

int main() {
    Message messages[MAX_MESSAGES];
    int messageCount = 0;

    readMessages(messages, &messageCount);
    checkMessages(messages, messageCount);
    printResults(messages, messageCount);

    return 0;
}