//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define MAX_KEYWORDS 10

// Structure to store spam keywords
typedef struct {
    char keywords[MAX_KEYWORDS][MAX_LENGTH];
    int count;
} KeywordList;

// Function to initialize the keyword list with predefined spam words
void initializeKeywords(KeywordList *list) {
    strcpy(list->keywords[0], "free");
    strcpy(list->keywords[1], "winner");
    strcpy(list->keywords[2], "click here");
    strcpy(list->keywords[3], "buy now");
    strcpy(list->keywords[4], "urgent");
    strcpy(list->keywords[5], "limited time");
    strcpy(list->keywords[6], "offer");
    strcpy(list->keywords[7], "discount");
    strcpy(list->keywords[8], "exclusive");
    strcpy(list->keywords[9], "act now");
    
    list->count = 10;
}

// Function to check if a message is spam based on keyword matching
bool isSpam(const char *message, KeywordList *list) {
    for(int i = 0; i < list->count; i++) {
        if (strstr(message, list->keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Main function to run the spam detection system
int main() {
    KeywordList keywordList;
    initializeKeywords(&keywordList);

    char messages[MAX_MESSAGES][MAX_LENGTH];
    int messageCount = 0;

    printf("Welcome to the Visionary Spam Detection System!\n");
    printf("Enter your messages one by one (type 'exit' to finish):\n");

    // Input loop for messages
    while (true) {
        printf("Message %d: ", messageCount + 1);
        fgets(messages[messageCount], MAX_LENGTH, stdin);
        
        // Remove newline character from the input
        messages[messageCount][strcspn(messages[messageCount], "\n")] = 0;

        if (strcmp(messages[messageCount], "exit") == 0) {
            break;
        }

        // Check for spam
        if (isSpam(messages[messageCount], &keywordList)) {
            printf("Message %d is flagged as SPAM!\n", messageCount + 1);
        } else {
            printf("Message %d is clean.\n", messageCount + 1);
        }

        messageCount++;
        if (messageCount >= MAX_MESSAGES) {
            printf("Maximum message limit reached. Exiting the program.\n");
            break;
        }
    }

    printf("Thank you for using the Visionary Spam Detection System!\n");
    return 0;
}