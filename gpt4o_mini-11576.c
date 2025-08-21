//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_SPAM_WORDS 100
#define MAX_WORD_LENGTH 50

// Function declarations
void toLowerCase(char *str);
int isSpam(char *message, char spamWords[MAX_SPAM_WORDS][MAX_WORD_LENGTH], int spamCount);
void displayResults(int totalMessages, int spamCount, int regularCount);

int main() {
    // Initiate spam words collection
    char spamWords[MAX_SPAM_WORDS][MAX_WORD_LENGTH] = {
        "win", "free", "money", "click", "offer", 
        "buy", "now", "limited", "urgent", "winner", 
        "cash", "prize", "risk-free", "guaranteed", "deal"
    };
    int spamCount = 14; // Total count of spam words
    int totalMessages = 0, spamMessages = 0, regularMessages = 0;
    
    printf("Welcome to the C Spam Detection System!\n");
    
    // Main loop to receive messages
    while (1) {
        char message[MAX_MESSAGE_LENGTH];

        printf("Enter a message (or type 'exit' to quit): ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        
        // Remove newline character at the end if present
        message[strcspn(message, "\n")] = 0;

        // Check for exit command
        if (strcmp(message, "exit") == 0) {
            break;
        }

        totalMessages++;

        // Convert message to lowercase for comparison
        char lowerMessage[MAX_MESSAGE_LENGTH];
        strcpy(lowerMessage, message);
        toLowerCase(lowerMessage);

        // Check for spam
        if (isSpam(lowerMessage, spamWords, spamCount)) {
            printf(">>> This message is likely SPAM! <<<\n");
            spamMessages++;
        } else {
            printf("This message seems fine! 😊\n");
            regularMessages++;
        }
        
        printf("Total Messages: %d | Spam Messages: %d | Regular Messages: %d\n", 
               totalMessages, spamMessages, regularMessages);
    }

    // Display final results
    displayResults(totalMessages, spamMessages, regularMessages);

    return 0;
}

// Function to convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message contains spam words
int isSpam(char *message, char spamWords[MAX_SPAM_WORDS][MAX_WORD_LENGTH], int spamCount) {
    for (int i = 0; i < spamCount; i++) {
        if (strstr(message, spamWords[i]) != NULL) {
            return 1; // Message contains spam word
        }
    }
    return 0; // No spam words found
}

// Function to display results at the end
void displayResults(int totalMessages, int spamCount, int regularCount) {
    printf("\n--- Final Results ---\n");
    printf("Total Messages Processed: %d\n", totalMessages);
    printf("Total Spam Messages Detected: %d\n", spamCount);
    printf("Total Regular Messages: %d\n", regularCount);
    printf("Thank you for using the C Spam Detection System! 🚀\n");
}