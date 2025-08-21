//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Defines the maximum length of a message
#define MAX_MESSAGE_LENGTH 1024

// Define the spam keywords
const char *spam_keywords[] = {
    "free",
    "win",
    "money",
    "offer",
    "click",
    "urgent",
    "limited time",
    "special",
    "exclusive",
    "congratulations"
};

// Define the number of spam keywords
#define NUM_SPAM_KEYWORDS 10

// Function to check if a message is spam
int is_spam(char *message) {
    // Convert the message to lowercase
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = tolower(message[i]);
    }

    // Check if the message contains any of the spam keywords
    for (int i = 0; i < NUM_SPAM_KEYWORDS; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1;
        }
    }

    // Return 0 if the message is not spam
    return 0;
}

// Function to test the spam detection system
int main() {
    // Get the message from the user
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Check if the message is spam
    int is_spam_result = is_spam(message);

    // Print the result
    if (is_spam_result) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}