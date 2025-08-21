//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MESSAGE_LIMIT 1000
#define SPAM_KEYWORDS_LIMIT 10
#define MAX_KEYWORD_LENGTH 30

// Structure to hold the spam keywords
typedef struct {
    char keywords[SPAM_KEYWORDS_LIMIT][MAX_KEYWORD_LENGTH];
    int count;
} SpamKeywords;

// Function to initialize spam keywords
void initializeSpamKeywords(SpamKeywords *spam) {
    strcpy(spam->keywords[0], "free");
    strcpy(spam->keywords[1], "win");
    strcpy(spam->keywords[2], "winner");
    strcpy(spam->keywords[3], "money");
    strcpy(spam->keywords[4], "credit");
    strcpy(spam->keywords[5], "urgent");
    strcpy(spam->keywords[6], "offer");
    strcpy(spam->keywords[7], "limited");
    strcpy(spam->keywords[8], "cash");
    strcpy(spam->keywords[9], "click");
    spam->count = 10; // setting the number of keywords
}

// Function to check if a message is spam
int isSpam(char *message, SpamKeywords spam) {
    int spamCount = 0;
    
    char *token = strtok(message, " ");
    while (token != NULL) {
        for (int i = 0; i < spam.count; i++) {
            if (strcasecmp(token, spam.keywords[i]) == 0) {
                spamCount++;
                break; // no need to check more keywords for this token
            }
        }
        token = strtok(NULL, " ");
    }

    return spamCount > 2; // If more than 2 spam keywords detected
}

// Function to clean the message and remove punctuation
void cleanMessage(char *message) {
    char *src = message;
    char *dst = message;

    while (*src) {
        if (isalnum((unsigned char)*src) || isspace(*src)) {
            *dst++ = *src; // copy valid character
        }
        src++;
    }
    *dst = '\0'; // null terminate the cleaned string
}

// Main function to execute the spam detection system
int main() {
    SpamKeywords spam;
    initializeSpamKeywords(&spam);
    
    char message[MESSAGE_LIMIT];
    printf("Welcome to the C Spam Detection System!\n");
    printf("Enter your message (Max %d characters, type 'exit' to quit):\n", MESSAGE_LIMIT-1);

    while (1) {
        fgets(message, MESSAGE_LIMIT, stdin);
        
        // Check for exit command
        if (strcasecmp(message, "exit\n") == 0) {
            printf("Exiting the Spam Detection System. Have a great day!\n");
            break;
        }

        // Clean the message
        cleanMessage(message);

        // Check if the message is spam
        if (isSpam(message, spam)) {
            printf("Warning: This message is likely SPAM!\n");
        } else {
            printf("This message is clean.\n");
        }
    }
    return 0;
}