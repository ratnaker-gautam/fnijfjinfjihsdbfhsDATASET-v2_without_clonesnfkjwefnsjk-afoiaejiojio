//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 512
#define SPAM_THRESHOLD 5

// Function to convert a string to lowercase
void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message is spam based on repeated words
int is_spam(char *message) {
    char *words[MAX_MESSAGE_LENGTH / 2];
    int word_count = 0;
    
    // Tokenize input message
    char *token = strtok(message, " ");
    while (token != NULL) {
        words[word_count] = token;
        word_count++;
        token = strtok(NULL, " ");
    }

    // Count occurrences of each word
    int spam_count = 0;
    for (int i = 0; i < word_count; i++) {
        int count = 1;
        for (int j = i + 1; j < word_count; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                count++;
                // Mark the word as counted by shifting subsequent tokens left
                for (int k = j; k < word_count - 1; k++) {
                    words[k] = words[k + 1];
                }
                word_count--;
                j--;
            }
        }
        if (count >= SPAM_THRESHOLD) {
            printf("Spam detected: %s repeated %d times\n", words[i], count);
            spam_count++;
        }
    }
    return spam_count > 0;
}

// Function to sanitize input message
void sanitize_input(char *message) {
    int j = 0;
    for (int i = 0; message[i] != '\0'; i++) {
        if (isprint(message[i]) || isspace(message[i])) {
            message[j++] = message[i];
        }
    }
    message[j] = '\0';
}

int main() {
    char message[MAX_MESSAGE_LENGTH];

    printf("Welcome to the Spam Detection System!\n");
    printf("Enter your message (or 'quit' to exit):\n");

    while (1) {
        printf("> ");
        fgets(message, sizeof(message), stdin);
        
        // Remove newline character
        message[strcspn(message, "\n")] = 0; 
        
        if (strcmp(message, "quit") == 0) {
            printf("Exiting the Spam Detection System. Goodbye!\n");
            break;
        }
        
        // Sanitize input
        sanitize_input(message);
        
        // Convert message to lowercase for comparison
        to_lower(message);
        
        // Check for spam
        if (is_spam(message)) {
            printf("The message is likely spam.\n");
        } else {
            printf("The message is clean.\n");
        }
    }

    return 0;
}