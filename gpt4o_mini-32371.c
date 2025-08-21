//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEYWORDS 10
#define MAX_MESSAGE_LENGTH 1000

void initializeSpamKeywords(char keywords[][20]) {
    strcpy(keywords[0], "free");
    strcpy(keywords[1], "win");
    strcpy(keywords[2], "winner");
    strcpy(keywords[3], "prize");
    strcpy(keywords[4], "cash");
    strcpy(keywords[5], "urgent");
    strcpy(keywords[6], "buy now");
    strcpy(keywords[7], "click here");
    strcpy(keywords[8], "limited time");
    strcpy(keywords[9], "risk-free");
}

int checkForSpam(char *message, char keywords[][20], int keywordCount) {
    int i, count = 0;

    for (i = 0; i < keywordCount; i++) {
        if (strstr(message, keywords[i]) != NULL) {
            printf("Spam Keyword Found: %s\n", keywords[i]);
            count++;
        }
    }

    return count;
}

void getUserMessage(char *message) {
    printf("Enter your message (max 1000 characters):\n");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = 0; // Remove the newline character
}

void displayAlert(int spamCount) {
    if (spamCount > 0) {
        printf("(!) Alert: Your message contains %d spam keywords! Please revise it.\n", spamCount);
    } else {
        printf("Well done! Your message is free of spam keywords! 🎉\n");
    }
}

int main() {
    char keywords[MAX_KEYWORDS][20];
    char userMessage[MAX_MESSAGE_LENGTH];

    printf("Welcome to the Spam Detection System! 😮\n");

    // Initialize spam keywords
    initializeSpamKeywords(keywords);

    // Get user message
    getUserMessage(userMessage);

    printf("Analyzing your message... \n");
    int spamCount = checkForSpam(userMessage, keywords, MAX_KEYWORDS);

    // Display alert based on spam detection result
    displayAlert(spamCount);

    printf("Thank you for using the Spam Detection System! 😊\n");
    return 0;
}