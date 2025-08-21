//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a spam message
#define MAX_MESSAGE_LENGTH 1024

// Define the minimum number of spam words required to classify a message as spam
#define MIN_SPAM_WORDS 5

// Define the list of spam words
const char *spam_words[] = {
    "free",
    "money",
    "win",
    "prize",
    "offer",
    "click",
    "subscribe",
    "unsubscribe",
    "remove",
    "stop"
};

// Define the number of spam words
const int num_spam_words = sizeof(spam_words) / sizeof(spam_words[0]);

// Function to check if a message is spam
int is_spam(const char *message) {
    // Count the number of spam words in the message
    int spam_word_count = 0;
    for (int i = 0; i < num_spam_words; i++) {
        if (strstr(message, spam_words[i]) != NULL) {
            spam_word_count++;
        }
    }

    // Return true if the number of spam words is greater than or equal to the minimum number of spam words required to classify a message as spam
    return spam_word_count >= MIN_SPAM_WORDS;
}

// Main function
int main() {
    // Get the message from the user
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter the message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Remove all non-alphabetic characters from the message
    for (int i = 0; i < strlen(message); i++) {
        if (!isalpha(message[i])) {
            message[i] = ' ';
        }
    }

    // Convert the message to lowercase
    for (int i = 0; i < strlen(message); i++) {
        message[i] = tolower(message[i]);
    }

    // Check if the message is spam
    int is_spam_result = is_spam(message);

    // Print the result
    if (is_spam_result) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}