//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 500

typedef struct {
    char sender[50];
    char message[MAX_LENGTH];
} Message;

// Function to simulate adding a message to the system
void add_message(Message messages[], int *count, const char *sender, const char *msg) {
    if (*count < MAX_MESSAGES) {
        strcpy(messages[*count].sender, sender);
        strncpy(messages[*count].message, msg, MAX_LENGTH - 1);
        messages[*count].message[MAX_LENGTH - 1] = '\0'; // Ensure null termination
        (*count)++;
    } else {
        printf("Error: Message storage is full!\n");
    }
}

// Function to detect spam messages
int is_spam(const char *msg) {
    const char *spam_keywords[] = {"free", "win", "click here", "offer", "limited time", "urgent", NULL};
    char lowercase_msg[MAX_LENGTH];
    
    // Convert message to lowercase for comparison
    for (int i = 0; msg[i]; i++) {
        lowercase_msg[i] = tolower((unsigned char)msg[i]);
    }
    lowercase_msg[strlen(msg)] = '\0'; // Ensure null termination

    // Check for spam keywords
    for (int i = 0; spam_keywords[i] != NULL; i++) {
        if (strstr(lowercase_msg, spam_keywords[i]) != NULL) {
            return 1; // Spam message detected
        }
    }
    
    return 0; // Not a spam message
}

// Function to display messages and identify spam
void display_messages(Message messages[], int count) {
    printf("Displaying Messages:\n");
    for (int i = 0; i < count; i++) {
        printf("From: %s\n", messages[i].sender);
        printf("Message: %s\n", messages[i].message);
        if (is_spam(messages[i].message)) {
            printf("Status: SPAM\n\n");
        } else {
            printf("Status: NOT SPAM\n\n");
        }
    }
}

int main() {
    Message messages[MAX_MESSAGES];
    int message_count = 0;

    // Simulate adding messages to the detection system
    add_message(messages, &message_count, "Alice", "Congratulations! You've won a free ticket.");
    add_message(messages, &message_count, "Bob", "Hey, how are you? Just checking in!");
    add_message(messages, &message_count, "Eve", "Act now! Limited time offer.");
    add_message(messages, &message_count, "Charlie", "Let's catch up this weekend.");
    add_message(messages, &message_count, "Mallory", "Click here to claim your prize!");

    // Display messages and their spam status
    display_messages(messages, message_count);

    return 0;
}