//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_MESSAGE_LENGTH 256
#define SPAM_KEYWORDS 5

// Array of known spam keywords
const char *spam_keywords[SPAM_KEYWORDS] = {"win", "free", "click", "buy now", "limited time"};

// Function to check if a message contains spam keywords
bool contains_spam(const char *message) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Function to log the spam messages to a file
void log_spam(const char *spam_message) {
    FILE *fp = fopen("spam_log.txt", "a");
    if (fp == NULL) {
        fprintf(stderr, "Error opening spam log file.\n");
        return;
    }
    fprintf(fp, "Spam detected: %s\n", spam_message);
    fclose(fp);
}

// Function to analyze messages for spam
void analyze_messages(char messages[MAX_MESSAGES][MAX_MESSAGE_LENGTH], int message_count) {
    for (int i = 0; i < message_count; i++) {
        if (contains_spam(messages[i])) {
            printf("spam detected: %s\n", messages[i]);
            log_spam(messages[i]);
        } else {
            printf("not spam: %s\n", messages[i]);
        }
    }
}

// Function to read messages inputted by the user
int read_messages(char messages[MAX_MESSAGES][MAX_MESSAGE_LENGTH]) {
    char buffer[MAX_MESSAGE_LENGTH];
    int count = 0;
    
    printf("Enter messages (type 'END' to finish):\n");
    while (count < MAX_MESSAGES) {
        fgets(buffer, sizeof(buffer), stdin);
        // Remove newline character
        buffer[strcspn(buffer, "\n")] = 0;
        
        if (strcmp(buffer, "END") == 0) {
            break;
        }
        
        strcpy(messages[count], buffer);
        count++;
    }
    return count;
}

// Main function
int main() {
    char messages[MAX_MESSAGES][MAX_MESSAGE_LENGTH];
    int message_count;

    message_count = read_messages(messages);
    analyze_messages(messages, message_count);

    printf("Spam detection completed. Check spam_log.txt for details.\n");
    return 0;
}