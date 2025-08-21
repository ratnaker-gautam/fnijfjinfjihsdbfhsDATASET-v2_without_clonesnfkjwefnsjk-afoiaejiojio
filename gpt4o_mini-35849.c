//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 1000
#define MAX_LENGTH 512
#define SPAM_KEYWORDS 5

// Define a futuristic struct to represent a message
typedef struct {
    char content[MAX_LENGTH];
    int is_spam;
} Message;

// Function to detect spam based on keywords
int isSpam(char *message, char spam_keywords[][MAX_LENGTH], int keyword_count) {
    for (int i = 0; i < keyword_count; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1; // Found spam
        }
    }
    return 0; // No spam found
}

// Function to analyze messages
void analyzeMessages(Message messages[], int count, char spam_keywords[][MAX_LENGTH], int keyword_count) {
    for (int i = 0; i < count; i++) {
        messages[i].is_spam = isSpam(messages[i].content, spam_keywords, keyword_count);
    }
}

// Function to display messages with spam detection result
void displayMessages(Message messages[], int count) {
    printf("\n---- Message Analysis ----\n");
    for (int i = 0; i < count; i++) {
        printf("[%s] %s\n", messages[i].is_spam ? "SPAM" : "SAFE", messages[i].content);
    }
}

// Function to load messages from a futuristic database (text file)
int loadMessages(const char *filename, Message messages[]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 0;
    }

    int count = 0;
    while (fgets(messages[count].content, MAX_LENGTH, file) != NULL && count < MAX_MESSAGES) {
        // Remove newline character
        messages[count].content[strcspn(messages[count].content, "\n")] = 0;
        count++;
    }

    fclose(file);
    return count;
}

// Function to save spam messages to a file for future analysis
void saveSpamMessages(Message messages[], int count) {
    FILE *file = fopen("spam_messages.txt", "w");
    if (file == NULL) {
        perror("Error opening file to save spam messages");
        return;
    }

    fprintf(file, "---- SPAM Messages ----\n");
    for (int i = 0; i < count; i++) {
        if (messages[i].is_spam) {
            fprintf(file, "%s\n", messages[i].content);
        }
    }

    fclose(file);
    printf("Spam messages saved to spam_messages.txt\n");
}

// Main function - The core of the spam detection system
int main() {
    Message messages[MAX_MESSAGES];

    // Define spam keywords for our futuristic society
    char spam_keywords[SPAM_KEYWORDS][MAX_LENGTH] = {
        "congratulations",
        "free money",
        "click here",
        "urgent",
        "winner"
    };

    // Load messages from a simulated database (text file)
    int message_count = loadMessages("messages.txt", messages);
    if (message_count == 0) {
        printf("No messages to analyze.\n");
        return 1;
    }

    // Analyze the messages for spam
    analyzeMessages(messages, message_count, spam_keywords, SPAM_KEYWORDS);

    // Display the results
    displayMessages(messages, message_count);

    // Save the spam messages for analysis
    saveSpamMessages(messages, message_count);

    return 0;
}