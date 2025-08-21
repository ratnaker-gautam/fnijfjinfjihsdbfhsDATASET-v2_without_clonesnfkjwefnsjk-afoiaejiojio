//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_SPAM_WORDS 10
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// Function prototypes
void loadSpamWords(char spamWords[][MAX_WORD_LENGTH], int *numSpamWords);
bool isSpam(const char *text, char spamWords[][MAX_WORD_LENGTH], int numSpamWords);

int main() {
    char spamWords[MAX_SPAM_WORDS][MAX_WORD_LENGTH];
    int numSpamWords = 0;
    
    // Load predefined spam words
    loadSpamWords(spamWords, &numSpamWords);
    
    // Text input from user
    printf("Enter text for spam detection (type 'exit' to quit):\n");
    
    char *inputText = NULL;
    size_t bufferSize = 0;

    while (true) {
        printf("> ");
        
        if (getline(&inputText, &bufferSize, stdin) == -1) {
            perror("Error reading input");
            free(inputText);
            return EXIT_FAILURE;
        }

        // Remove newline character from input, if present
        size_t len = strlen(inputText);
        if (len > 0 && inputText[len - 1] == '\n') {
            inputText[len - 1] = '\0';
        }

        // Check for exit command
        if (strcmp(inputText, "exit") == 0) {
            break;
        }

        // Spam detection
        if (isSpam(inputText, spamWords, numSpamWords)) {
            printf("Warning: The text you entered may be spam!\n");
        } else {
            printf("The text appears to be safe.\n");
        }
    }

    free(inputText);
    return EXIT_SUCCESS;
}

// Function to load spam words from predefined list
void loadSpamWords(char spamWords[][MAX_WORD_LENGTH], int *numSpamWords) {
    const char *predefinedSpamWords[MAX_SPAM_WORDS] = {
        "free",
        "money",
        "winner",
        "click",
        "buy",
        "discount",
        "offer",
        "urgent",
        "risk-free",
        "act now"
    };

    *numSpamWords = ARRAY_SIZE(predefinedSpamWords);
    for (int i = 0; i < *numSpamWords; i++) {
        strncpy(spamWords[i], predefinedSpamWords[i], MAX_WORD_LENGTH - 1);
        spamWords[i][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
    }
}

// Function to check if the given text contains any spam words
bool isSpam(const char *text, char spamWords[][MAX_WORD_LENGTH], int numSpamWords) {
    for (int i = 0; i < numSpamWords; i++) {
        // Check if the spam word is found in the text
        if (strstr(text, spamWords[i]) != NULL) {
            return true; // Found a spam word
        }
    }
    return false; // No spam words found
}