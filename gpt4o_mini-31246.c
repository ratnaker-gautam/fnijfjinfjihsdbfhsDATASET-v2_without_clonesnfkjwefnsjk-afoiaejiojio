//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Maximum number of spam keywords
#define MAX_KEYWORDS 100
// Maximum length of a message
#define MAX_MESSAGE_LENGTH 512

// Function to check if the message contains spam keywords
int is_spam(const char *message, const char *keywords[], int keyword_count) {
    for (int i = 0; i < keyword_count; i++) {
        if (strstr(message, keywords[i]) != NULL) {
            return 1; // Spam detected
        }
    }
    return 0; // No spam
}

// Function to display spam keywords
void display_keywords(const char *keywords[], int keyword_count) {
    printf("Spam Keywords:\n");
    for (int i = 0; i < keyword_count; i++) {
        printf("- %s\n", keywords[i]);
    }
}

int main() {
    char *spam_keywords[MAX_KEYWORDS] = {
        "money", "free", "win", "winner", "urgent", 
        "exclusive", "offer", "click here", "subscribe",
        "buy now", "limited time", "guaranteed", "risk-free"
    };
    int num_keywords = 13;  // Number of keywords in the predefined list

    char message[MAX_MESSAGE_LENGTH];
    
    // Display the list of spam keywords
    display_keywords(spam_keywords, num_keywords);

    // Infinite loop to allow continuous input until user decides to exit
    while (1) {
        printf("\nEnter a message (or type 'exit' to quit): ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        
        // Remove the newline character from fgets
        message[strcspn(message, "\n")] = 0;

        // Check for exit condition
        if (strcmp(message, "exit") == 0) {
            printf("Exiting the spam detection system. Goodbye!\n");
            break;
        }

        // Check for spam
        if (is_spam(message, spam_keywords, num_keywords)) {
            printf("Warning: The message contains spam keywords!\n");
        } else {
            printf("The message is clean. No spam detected.\n");
        }
    }

    return 0;
}