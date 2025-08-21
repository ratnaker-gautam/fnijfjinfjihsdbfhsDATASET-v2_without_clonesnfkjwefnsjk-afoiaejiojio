//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a message
#define MAX_MSG_SIZE 1024

// Define the number of spam keywords
#define NUM_KEYWORDS 10

// Define the spam keywords
const char *spam_keywords[] = {
    "free",
    "money",
    "win",
    "prize",
    "offer",
    "sale",
    "discount",
    "click here",
    "unsubscribe",
    "remove"
};

// Function to check if a message is spam
int is_spam(const char *msg) {
    // Check if the message contains any of the spam keywords
    for (int i = 0; i < NUM_KEYWORDS; i++) {
        if (strstr(msg, spam_keywords[i]) != NULL) {
            return 1;
        }
    }

    // Otherwise, the message is not spam
    return 0;
}

// Main function
int main() {
    // Get the message from the user
    char msg[MAX_MSG_SIZE];
    printf("Enter the message: ");
    fgets(msg, MAX_MSG_SIZE, stdin);

    // Check if the message is spam
    if (is_spam(msg)) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}