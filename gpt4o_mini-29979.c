//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MSG_LEN 256
#define NUM_KEYWORDS 7

// List of keywords commonly found in spam messages
const char *spam_keywords[NUM_KEYWORDS] = {
    "win", 
    "free", 
    "winner", 
    "money", 
    "credit", 
    "risk-free", 
    "guaranteed"
};

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message is spam
bool is_spam(const char *message) {
    char msg_copy[MAX_MSG_LEN];
    strncpy(msg_copy, message, MAX_MSG_LEN);
    to_lowercase(msg_copy);
    
    for (int i = 0; i < NUM_KEYWORDS; i++) {
        if (strstr(msg_copy, spam_keywords[i]) != NULL) {
            return true; // Found a spam keyword
        }
    }
    return false; // No spam keywords found
}

// Function to read messages from a file and check each for spam
void check_messages(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char message[MAX_MSG_LEN];
    int spam_count = 0;
    int total_count = 0;

    while (fgets(message, MAX_MSG_LEN, file)) {
        total_count++;
        // Remove newline character if present
        message[strcspn(message, "\n")] = 0;  
        
        if (is_spam(message)) {
            printf("Spam detected: %s\n", message);
            spam_count++;
        }
    }

    fclose(file);
    printf("Total messages checked: %d\n", total_count);
    printf("Total spam messages found: %d\n", spam_count);
}

// Main function to run the spam detection system
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    check_messages(argv[1]);
    return EXIT_SUCCESS;
}