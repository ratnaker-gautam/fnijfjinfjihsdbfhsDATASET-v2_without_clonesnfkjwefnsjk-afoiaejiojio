//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 512

// Structure to store message details
typedef struct {
    char text[MAX_LENGTH];
    int spamScore;
} Message;

// Function to calculate spam score for a message
int calculateSpamScore(const char *message) {
    int score = 0;

    // Keywords that indicate spam
    const char *spamKeywords[] = {
        "free", "winner", "cash", "prize", "urgent", "click here", 
        "call now", "offer", "buy now", "exclusive", "limited time", 
        "act now", "subscribe", "spam"
    };

    // Count the occurrences of spam keywords in the message
    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        const char *keyword = spamKeywords[i];
        char *tempMessage = strdup(message); // Duplicate message for use with strtok
        char *token = strtok(tempMessage, " ");

        while (token) {
            if (strcasecmp(token, keyword) == 0) {
                score++;
            }
            token = strtok(NULL, " ");
        }
        free(tempMessage); // Free duplicated message
    }

    // Check for excessive capitalization
    int uppercaseCount = 0;
    for (int i = 0; message[i] != '\0'; i++) {
        if (isupper(message[i])) {
            uppercaseCount++;
        }
    }

    // Increase score for excessive uppercase letters
    if (uppercaseCount > strlen(message) / 2) { // More than 50% uppercase
        score += 2;
    }

    // Increase score for excessive punctuation
    int punctuationCount = 0;
    for (int i = 0; message[i] != '\0'; i++) {
        if (ispunct(message[i])) {
            punctuationCount++;
        }
    }

    if (punctuationCount > strlen(message) / 5) { // More than 20% punctuation
        score += 2;
    }

    return score;
}

// Function to display spam messages
void displaySpamMessages(Message messages[], int messageCount) {
    printf("\nDetected Spam Messages:\n");
    for (int i = 0; i < messageCount; i++) {
        if (messages[i].spamScore >= 3) { // Set threshold for spam detection
            printf("Message: %s\n", messages[i].text);
            printf("Spam Score: %d\n\n", messages[i].spamScore);
        }
    }
}

// Main function
int main() {
    Message messages[MAX_MESSAGES];
    int messageCount = 0;

    printf("Welcome to the C Spam Detection System!\n");
    printf("Please enter your messages (type 'exit' to finish):\n");

    while (messageCount < MAX_MESSAGES) {
        printf("Message %d: ", messageCount + 1);
        fgets(messages[messageCount].text, MAX_LENGTH, stdin);
        
        // Remove newline character from the input
        messages[messageCount].text[strcspn(messages[messageCount].text, "\n")] = 0;

        // Exit condition
        if (strcasecmp(messages[messageCount].text, "exit") == 0) {
            break;
        }

        // Calculate and store the spam score
        messages[messageCount].spamScore = calculateSpamScore(messages[messageCount].text);
        messageCount++;
    }

    // Display the spam messages detected
    displaySpamMessages(messages, messageCount);

    return 0;
}