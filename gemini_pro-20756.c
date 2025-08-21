//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Blacklist of known spam words
const char *blacklist[] = {
    "FREE", "URGENT", "CASH", "WIN", "AMAZING", "OFFER"
};

// Contextual filtering rules
const char *contextRules[] = {
    "lose weight in a week",
    "make money fast",
    "your email has been hacked"
};

// Function to check if a word exists in an array
int inArray(const char *word, const char *arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(word, arr[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a message is spam
int isSpam(const char *message) {
    char *words[100]; // Assuming messages won't have more than 100 words
    int numWords = 0;
    int inBlacklist = 0;
    int triggerContextRule = 0;

    // Split message into words
    char *word = strtok(message, " ");
    while (word != NULL) {
        words[numWords++] = word;
        word = strtok(NULL, " ");
    }

    // Check for blacklist words
    for (int i = 0; i < numWords; i++) {
        if (inArray(words[i], blacklist, sizeof(blacklist) / sizeof(char*))) {
            inBlacklist = 1;
            break;
        }
    }

    // Check for context-dependent rules
    for (int i = 0; i < numWords; i++) {
        for (int j = 0; j < sizeof(contextRules) / sizeof(char*); j++) {
            if (strstr(message, contextRules[j]) != NULL) {
                triggerContextRule = 1;
                break;
            }
        }
        if (triggerContextRule) {
            break;
        }
    }

    // Return whether message is spam
    return inBlacklist || triggerContextRule;
}

int main() {
    // Test messages
    char *messages[] = {
        "Hello, I'm not spam",
        "FREE offer! Click here to win prizes",
        "Urgent: You need to pay your credit card bill",
        "Lose weight fast with our secret formula",
        "Your email has been hacked"
    };

    // Check messages for spam
    for (int i = 0; i < sizeof(messages) / sizeof(char*); i++) {
        printf("Message %d: %s\n", i + 1, messages[i]);
        printf("Is Spam: %s\n\n", isSpam(messages[i]) ? "YES" : "NO");
    }

    return 0;
}