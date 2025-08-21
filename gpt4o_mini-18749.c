//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORD_COUNT 5

// Function to check if a message is spam
int isSpam(char *message, char spam_keywords[][MAX_LENGTH], int keyword_count) {
    for (int i = 0; i < keyword_count; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1; // Found a spam keyword!
        }
    }
    return 0; // No spam detected
}

// Function to clear the input buffer
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Main function
int main() {
    char *messages[MAX_MESSAGES];
    char spam_keywords[SPAM_KEYWORD_COUNT][MAX_LENGTH] = {
        "win money", "limited time offer", "free gift", "click here", "urgent"
    };

    int message_count = 0;

    printf("🎉 Welcome to the Amazing Spam Detection System! 🎉\n\n");
    
    while (message_count < MAX_MESSAGES) {
        // Allocate memory for the message
        messages[message_count] = (char *)malloc(MAX_LENGTH * sizeof(char));
        
        if (messages[message_count] == NULL) {
            fprintf(stderr, "Memory allocation failed! Exiting...\n");
            exit(EXIT_FAILURE);
        }
        
        printf("🔍 Please enter message %d (or type 'exit' to quit): ", message_count + 1);
        fgets(messages[message_count], MAX_LENGTH, stdin);
        messages[message_count][strcspn(messages[message_count], "\n")] = 0; // Remove newline character

        // Check for exit condition
        if (strcmp(messages[message_count], "exit") == 0) {
            free(messages[message_count]); // Free allocated memory
            break;
        }

        // Detect if the message is spam
        if (isSpam(messages[message_count], spam_keywords, SPAM_KEYWORD_COUNT)) {
            printf("🚨 Message %d is SPAM! 🚨\n", message_count + 1);
        } else {
            printf("✅ Message %d is SAFE! ✅\n", message_count + 1);
        }

        message_count++;
    }

    printf("\n🎊 You entered %d messages. Thank you for using the Spam Detection System! 🎊\n", message_count);

    // Free allocated memory
    for (int i = 0; i < message_count; i++) {
        free(messages[i]);
    }
    
    return 0;
}