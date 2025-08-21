//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_MSG_LENGTH 1024
#define SPAM_KEYWORDS 10

// List of spam keywords
const char *spam_keywords[SPAM_KEYWORDS] = {
    "win", "free", "urgent", "winner", "money",
    "cash", "prize", "offer", "exclusive", "click"
};

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check for spam words
bool contains_spam(const char *message) {
    char temp_msg[MAX_MSG_LENGTH];
    strncpy(temp_msg, message, MAX_MSG_LENGTH);
    to_lowercase(temp_msg);

    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(temp_msg, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Function to gather user input
void input_message(char *message) {
    printf("Enter your message (up to %d characters):\n", MAX_MSG_LENGTH-1);
    fgets(message, MAX_MSG_LENGTH, stdin);
    
    // Remove trailing newline character from fgets
    message[strcspn(message, "\n")] = 0;
}

// Main function
int main() {
    char message[MAX_MSG_LENGTH];
    
    printf("Welcome to the C Spam Detection System!\n");
    printf("We will help you identify spammy messages...\n\n");

    while (true) {
        input_message(message);
        
        if (strlen(message) == 0) {
            printf("No message entered. Exiting...\n");
            break;
        }

        if (contains_spam(message)) {
            printf("🚫 Spam Detected! Your message contains spammy keywords.\n");
        } else {
            printf("✅ Your message is clean! No spam detected.\n");
        }

        // Ask user if they want to check another message
        char choice;
        printf("Would you like to check another message? (y/n): ");
        scanf(" %c", &choice);
        getchar(); // consume the newline character after scanf
        
        if (tolower(choice) != 'y') {
            printf("Thank you for using the Spam Detection System! Goodbye!\n");
            break;
        }
    }
    
    return 0;
}