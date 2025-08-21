//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 1000
#define MAX_SPAM_KEYWORDS 10
#define SPAM_KEYWORD_LENGTH 50

// Function to check if a message contains spam keywords
int containsSpam(char *message, char spamKeywords[MAX_SPAM_KEYWORDS][SPAM_KEYWORD_LENGTH], int keywordCount) {
    for (int i = 0; i < keywordCount; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // Spam detected
        }
    }
    return 0; // No spam found
}

// Function to load spam keywords from a file
int loadSpamKeywords(char spamKeywords[MAX_SPAM_KEYWORDS][SPAM_KEYWORD_LENGTH], const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        return -1;
    }

    int count = 0;
    while (count < MAX_SPAM_KEYWORDS && fgets(spamKeywords[count], SPAM_KEYWORD_LENGTH, file) != NULL) {
        strtok(spamKeywords[count], "\n"); // Remove newline character
        count++;
    }

    fclose(file);
    return count;
}

// Function to get user input
void getUserInput(char *message) {
    printf("Enter your message (up to 1000 characters): ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    strtok(message, "\n"); // Remove newline character
}

// Main program
int main() {
    char spamKeywords[MAX_SPAM_KEYWORDS][SPAM_KEYWORD_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    
    // Load spam keywords from the file
    int keywordCount = loadSpamKeywords(spamKeywords, "spam_keywords.txt");
    if (keywordCount < 0) {
        return EXIT_FAILURE;
    }

    // Get user input
    getUserInput(message);

    // Check for spam
    if (containsSpam(message, spamKeywords, keywordCount)) {
        printf("Spam detected in the message!\n");
    } else {
        printf("The message is clean.\n");
    }

    return EXIT_SUCCESS;
}