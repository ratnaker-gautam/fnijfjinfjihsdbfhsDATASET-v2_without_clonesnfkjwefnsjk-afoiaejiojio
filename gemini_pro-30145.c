//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum size of a spam message
#define MAX_MESSAGE_SIZE 1024

// Define the list of spam keywords
const char *spam_keywords[] = {
    "free",
    "money",
    "win",
    "prize",
    "offer",
    "discount",
    "sale",
    "click",
    "link",
    "urgent",
    "important",
    "limited time",
    "exclusive",
    "act now",
    "don't miss out"
};

// Define the number of spam keywords
const int num_spam_keywords = sizeof(spam_keywords) / sizeof(char *);

// Function to check if a message is spam
int is_spam(const char *message) {
    // Check if the message contains any spam keywords
    for (int i = 0; i < num_spam_keywords; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1;
        }
    }

    // Check if the message is in all caps
    int is_all_caps = 1;
    for (int i = 0; i < strlen(message); i++) {
        if (islower(message[i])) {
            is_all_caps = 0;
            break;
        }
    }
    if (is_all_caps) {
        return 1;
    }

    // Check if the message contains a lot of exclamation marks
    int num_exclamation_marks = 0;
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] == '!') {
            num_exclamation_marks++;
        }
    }
    if (num_exclamation_marks > 5) {
        return 1;
    }

    // Otherwise, the message is not spam
    return 0;
}

// Main function
int main() {
    // Get the message from the user
    char message[MAX_MESSAGE_SIZE];
    printf("Enter the message: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);

    // Check if the message is spam
    int is_spam_message = is_spam(message);

    // Print the result
    if (is_spam_message) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}