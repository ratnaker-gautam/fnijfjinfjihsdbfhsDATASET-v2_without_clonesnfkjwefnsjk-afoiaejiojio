//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Define structure to hold message details
typedef struct {
    char content[MAX_LENGTH];
    int spamScore;
} Message;

// Function to calculate spam score from the content of a message
int calculateSpamScore(char *message) {
    int score = 0;

    // List of common spam trigger words
    const char *spamWords[] = {
        "free", "win", "winner", "billions", "cash", "money", "urgent", "important", "now",
        "risk-free", "satisfaction", "100% no cost", "satisfaction guarantee", "click here"
    };

    // Convert message to lowercase for case-insensitive comparison
    for (int i = 0; message[i]; i++) {
        message[i] = tolower(message[i]);
    }

    // Check for spam words in the message
    for (int i = 0; i < sizeof(spamWords) / sizeof(spamWords[0]); i++) {
        if (strstr(message, spamWords[i]) != NULL) {
            score += 2; // Increment score for each spam word found
        }
    }

    // Check for excessive punctuation
    int punctuationCount = 0;
    for (int i = 0; message[i]; i++) {
        if (ispunct(message[i])) {
            punctuationCount++;
        }
    }
    if (punctuationCount > 5) {
        score += 3; // Add 3 points for excessive punctuation
    }

    // Consider length of message
    if (strlen(message) < 20) {
        score -= 1; // Deduct 1 point for very short messages
    } else if (strlen(message) > 100) {
        score += 2; // Add 2 points for very long messages
    }

    return score;
}

// Function to categorize messages into spam or not spam
void categorizeMessages(Message messages[], int messageCount) {
    printf("\nCategorized Messages:\n");
    for (int i = 0; i < messageCount; i++) {
        printf("Message %d: \"%s\"\n", i + 1, messages[i].content);
        if (messages[i].spamScore >= 5) {
            printf("Status: SPAM (Score: %d)\n", messages[i].spamScore);
        } else {
            printf("Status: NOT SPAM (Score: %d)\n", messages[i].spamScore);
        }
    }
}

int main() {
    Message messages[MAX_MESSAGES];
    int messageCount = 0;
    char input[MAX_LENGTH];

    printf("Welcome to the C Spam Detection System!\n");
    printf("Enter messages (type 'exit' to finish):\n");

    while (messageCount < MAX_MESSAGES) {
        printf("Message %d: ", messageCount + 1);
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break; // Exit if user types 'exit'
        }

        // Store message and calculate spam score
        strcpy(messages[messageCount].content, input);
        messages[messageCount].spamScore = calculateSpamScore(input);
        messageCount++;
    }

    categorizeMessages(messages, messageCount);

    return 0;
}