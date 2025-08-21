//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORD_COUNT 5

// Function to check if a message contains any spam keywords
int is_spam(const char *message, const char *spam_keywords[], int keyword_count) {
    for (int i = 0; i < keyword_count; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1; // Message is spam
        }
    }
    return 0; // Message is not spam
}

// Function to load messages from a file
int load_messages(const char *filename, char messages[MAX_MESSAGES][MAX_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return 0; // Return 0 if file cannot be opened
    }

    int count = 0;
    while (fgets(messages[count], MAX_LENGTH, file) && count < MAX_MESSAGES) {
        messages[count][strcspn(messages[count], "\n")] = 0; // Remove newline character
        count++;
    }
    
    fclose(file);
    return count; // Return number of loaded messages
}

// Function to display messages
void display_messages(const char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s\n", messages[i]);
    }
}

// Function to flag spam messages
void flag_spam_messages(const char messages[MAX_MESSAGES][MAX_LENGTH], int count, const char *spam_keywords[], int keyword_count) {
    printf("\nSpam Messages Detected:\n");
    for (int i = 0; i < count; i++) {
        if (is_spam(messages[i], spam_keywords, keyword_count)) {
            printf("SPAM: %s\n", messages[i]);
        }
    }
}

int main() {
    // Define spam keywords
    const char *spam_keywords[SPAM_KEYWORD_COUNT] = {
        "free",
        "win",
        "credit",
        "money",
        "urgent"
    };

    // Array to hold messages
    char messages[MAX_MESSAGES][MAX_LENGTH];
    
    // Load messages from "messages.txt"
    int message_count = load_messages("messages.txt", messages);
    if (message_count == 0) {
        return 1; // Exit if no messages were loaded
    }

    // Display loaded messages
    printf("Loaded Messages:\n");
    display_messages(messages, message_count);

    // Flag and display spam messages
    flag_spam_messages(messages, message_count, spam_keywords, SPAM_KEYWORD_COUNT);
    
    return 0;
}