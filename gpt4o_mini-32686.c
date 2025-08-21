//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 1024
#define BLACKLIST_WORDS 5
#define SPAM_CONFIRM_THRESHOLD 3

const char *blacklist[BLACKLIST_WORDS] = {
    "money",
    "free",
    "win",
    "urgent",
    "click"
};

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to count occurrences of blacklist words in a message
int countSpamWords(const char *message) {
    int count = 0;
    char tempMessage[MAX_MESSAGE_LENGTH];

    // Copy the message to a temporary variable for manipulation
    strncpy(tempMessage, message, MAX_MESSAGE_LENGTH);
    toLowerCase(tempMessage);

    // Count each blacklist word in the message
    for (int i = 0; i < BLACKLIST_WORDS; i++) {
        if (strstr(tempMessage, blacklist[i]) != NULL) {
            count++;
        }
    }

    return count;
}

// Function to read input from the user
void getUserInput(char *buffer, size_t size) {
    printf("Please enter your message:\n");
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove newline character if present
        buffer[strcspn(buffer, "\n")] = 0;
    }
}

// Function to detect spam in the message
void detectSpam(const char *message) {
    int spamCount = countSpamWords(message);

    printf("Analyzing your message...\n");
    printf("Number of suspicious words: %d\n", spamCount);

    if (spamCount >= SPAM_CONFIRM_THRESHOLD) {
        printf("WARNING: This message may be considered as SPAM!\n");
        printf("Consider revising it to avoid any issues!\n");
    } else {
        printf("Your message looks good! No SPAM detected.\n");
    }
}

// Main function to run the Spam Detection System
int main(void) {
    char message[MAX_MESSAGE_LENGTH];

    printf("Welcome to the Mind-Bending Spam Detection System!\n");
    printf("Your messages will be analyzed for potential SPAM.\n");

    while (1) {
        getUserInput(message, sizeof(message));
        
        if (strcmp(message, "exit") == 0) {
            printf("Exiting the Spam Detection System. Stay safe!\n");
            break;
        }

        detectSpam(message);
        printf("\nWould you like to analyze another message? (yes/no)\n");
        
        char response[4];
        getUserInput(response, sizeof(response));

        if (strcasecmp(response, "no") == 0) {
            printf("Exiting the Spam Detection System. Have a great day!\n");
            break;
        }
    }

    return 0;
}