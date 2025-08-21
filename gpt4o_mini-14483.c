//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: genius
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MSG_LENGTH 256
#define SPAM_KEYWORDS 5

// Define a structure for holding spam keywords
typedef struct {
    char keywords[SPAM_KEYWORDS][20]; // List of spam keywords
} SpamCriteria;

// Function declarations
void initializeSpamKeywords(SpamCriteria *spam);
int isSpamMessage(SpamCriteria *spam, const char *message);
void convertToLower(char *str);
void getMessageInput(char *output);

int main() {
    SpamCriteria spam;
    char message[MAX_MSG_LENGTH];

    initializeSpamKeywords(&spam);

    printf("Welcome to the C Spam Detection System!\n");
    while (1) {
        printf("\nPlease enter a message to check (or 'exit' to quit): ");
        getMessageInput(message);

        // Check if user wants to exit
        if (strcmp(message, "exit") == 0) {
            printf("Exiting the system. Goodbye!\n");
            break;
        }

        // Check if the message is spam
        if (isSpamMessage(&spam, message)) {
            printf("Alert: The message is classified as SPAM!\n");
        } else {
            printf("The message is clean.\n");
        }
    }

    return 0;
}

void initializeSpamKeywords(SpamCriteria *spam) {
    // Initialize common spam keywords
    strcpy(spam->keywords[0], "offer");
    strcpy(spam->keywords[1], "win");
    strcpy(spam->keywords[2], "free");
    strcpy(spam->keywords[3], "click");
    strcpy(spam->keywords[4], "urgent");
}

int isSpamMessage(SpamCriteria *spam, const char *message) {
    char tempMessage[MAX_MSG_LENGTH];
    strcpy(tempMessage, message);
    convertToLower(tempMessage); // Convert message to lowercase for comparison

    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(tempMessage, spam->keywords[i]) != NULL) {
            return 1; // Message contains a spam keyword
        }
    }
    return 0; // No spam keywords found
}

void convertToLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]); // convert character to lowercase
    }
}

void getMessageInput(char *output) {
    fgets(output, MAX_MSG_LENGTH, stdin);
    // Remove trailing newline character from input
    size_t len = strlen(output);
    if (len > 0 && output[len - 1] == '\n') {
        output[len - 1] = '\0';
    }
}