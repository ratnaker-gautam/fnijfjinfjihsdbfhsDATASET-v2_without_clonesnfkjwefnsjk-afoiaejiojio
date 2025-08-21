//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a spam message
#define MAX_MESSAGE_LENGTH 1024

// Define the minimum length of a spam message
#define MIN_MESSAGE_LENGTH 10

// Define the maximum number of spam words in a message
#define MAX_SPAM_WORDS 10

// Define the minimum number of spam words in a message
#define MIN_SPAM_WORDS 3

// Define the spam words
char *spam_words[] = {
    "free",
    "money",
    "win",
    "prize",
    "click",
    "here",
    "now",
    "today",
    "limited",
    "offer"
};

// Define the number of spam words
int num_spam_words = sizeof(spam_words) / sizeof(char *);

// Define the function to detect spam
int detect_spam(char *message) {
    // Check if the message is too short or too long
    if (strlen(message) < MIN_MESSAGE_LENGTH || strlen(message) > MAX_MESSAGE_LENGTH) {
        return 0;
    }

    // Check if the message contains any spam words
    int num_spam_words_in_message = 0;
    for (int i = 0; i < num_spam_words; i++) {
        if (strstr(message, spam_words[i])) {
            num_spam_words_in_message++;
        }
    }

    // Check if the message contains enough spam words
    if (num_spam_words_in_message >= MIN_SPAM_WORDS && num_spam_words_in_message <= MAX_SPAM_WORDS) {
        return 1;
    }

    // Otherwise, the message is not spam
    return 0;
}

// Define the main function
int main() {
    // Get the spam message from the user
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter the spam message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Detect spam
    int is_spam = detect_spam(message);

    // Print the result
    if (is_spam) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}