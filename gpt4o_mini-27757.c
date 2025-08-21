//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024
#define SPAM_WORDS 10
#define MAX_SPAM_LENGTH 50

const char *spamWords[SPAM_WORDS] = {
    "win", "free", "winner", "click", "prize",
    "money", "offer", "urgent", "risk-free", "buy now"
};

int isSpam(const char *message) {
    // Convert the message to lowercase for case-insensitive comparison
    char lowerMessage[MAX_INPUT_LENGTH];
    for (int i = 0; message[i]; i++) {
        lowerMessage[i] = tolower(message[i]);
    }
    lowerMessage[strlen(message)] = '\0';
    
    // Check each spam word against the message
    for (int i = 0; i < SPAM_WORDS; i++) {
        if (strstr(lowerMessage, spamWords[i]) != NULL) {
            return 1; // Found a spam word
        }
    }
    return 0; // No spam words found
}

void printBanner() {
    printf("****************************************\n");
    printf("*           SPAM DETECTION SYSTEM      *\n");
    printf("****************************************\n");
    printf("Enter your message below:\n");
}

void removeNewlines(char *input) {
    char *pos;
    if ((pos = strchr(input, '\n')) != NULL) {
        *pos = '\0';
    }
}

int main() {
    char inputMessage[MAX_INPUT_LENGTH];

    printBanner();

    while (1) {
        printf("Message: ");
        if (fgets(inputMessage, sizeof(inputMessage), stdin) == NULL) {
            break; // End program on EOF
        }
        removeNewlines(inputMessage); // Remove the newline character

        // Check if the message indicates intent to exit
        if (strcmp(inputMessage, "exit") == 0) {
            printf("Exiting the Spam Detection System. Goodbye!\n");
            break;
        }

        // Detect spam
        if (isSpam(inputMessage)) {
            printf("Warning: Your message is potentially SPAM!\n");
        } else {
            printf("Your message is clean!\n");
        }
    }

    return 0;
}