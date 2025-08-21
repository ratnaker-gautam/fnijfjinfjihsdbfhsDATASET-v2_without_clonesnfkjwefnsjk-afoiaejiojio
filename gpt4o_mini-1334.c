//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define SPAM_KEYWORDS 10
#define MAX_MESSAGE_LENGTH 500

const char *spam_keywords[SPAM_KEYWORDS] = {
    "free", "call now", "limited time", "urgent", "winner",
    "money back", "100% satisfied", "join millions", "risk-free", "click here"
};

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message contains any spam keywords
bool contains_spam(const char *message) {
    char lower_message[MAX_MESSAGE_LENGTH];
    strcpy(lower_message, message);
    to_lowercase(lower_message);
    
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(lower_message, spam_keywords[i]) != NULL) {
            return true; // Found a spam keyword
        }
    }
    return false; // No spam keywords found
}

// Function to analyze the message and provide feedback
void analyze_message(const char *message) {
    if (contains_spam(message)) {
        printf("ALERT: Spam detected in your message!\n");
    } else {
        printf("Status: Your message seems safe.\n");
    }
}

// Function to read user input
void read_input(char *buffer, size_t length) {
    printf("Enter your message: ");
    if (fgets(buffer, length, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character
    }
}

// Function that provides feedback in a paranoid manner
void paranoid_feedback() {
    printf("** WARNING: The internet is not a safe place! **\n");
    printf("Ensure that your data privacy is being protected!\n");
    printf("Double-check messages before sending. Stay vigilant!\n");
}

// Simple interface for the spam detection system
int main() {
    char user_input[MAX_INPUT_LENGTH];
    
    printf("==== SPAM DETECTION SYSTEM ====\n");
    printf("A paranoid approach to safeguarding your communications!\n");

    while (true) {
        read_input(user_input, sizeof(user_input));
        
        if (strcmp(user_input, "exit") == 0) {
            printf("Exiting the program. Stay safe online!\n");
            break;
        }
        
        analyze_message(user_input);
        paranoid_feedback();
        printf("\n");
    }
    
    return 0;
}