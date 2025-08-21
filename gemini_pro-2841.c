//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of words in a spam message
#define MAX_WORDS 100

// Define the maximum length of a word in a spam message
#define MAX_WORD_LENGTH 20

// Define the minimum number of repeated words required to trigger a spam alert
#define MIN_REPEATED_WORDS 3

// Create a function to check if a word is in a list of spam words
int is_spam_word(char *word, char **spam_words, int num_spam_words) {
    for (int i = 0; i < num_spam_words; i++) {
        if (strcmp(word, spam_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Create a function to count the number of repeated words in a message
int count_repeated_words(char *message, char **spam_words, int num_spam_words) {
    int num_repeated_words = 0;

    // Create an array to store the count of each word in the message
    int word_counts[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i] = 0;
    }

    // Tokenize the message into words
    char *token = strtok(message, " ");
    while (token != NULL) {
        // Convert the word to lowercase
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Check if the word is in the list of spam words
        if (is_spam_word(token, spam_words, num_spam_words)) {
            // Increment the count of the word
            word_counts[num_repeated_words++]++;
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    return num_repeated_words;
}

// Create a function to check if a message is spam
int is_spam(char *message, char **spam_words, int num_spam_words) {
    // Count the number of repeated words in the message
    int num_repeated_words = count_repeated_words(message, spam_words, num_spam_words);

    // Check if the number of repeated words is greater than or equal to the minimum number of repeated words required to trigger a spam alert
    if (num_repeated_words >= MIN_REPEATED_WORDS) {
        return 1;
    }

    return 0;
}

// Create a function to test the spam detection system
void test_spam_detection_system() {
    // Create a list of spam words
    char *spam_words[] = {"free", "money", "click", "here", "win"};
    int num_spam_words = sizeof(spam_words) / sizeof(char *);

    // Create a list of messages to test
    char *messages[] = {
        "This is a legitimate message.",
        "This is a spam message. Click here to win free money!",
        "This is another spam message. You won't believe what happens next!",
        "This is a legitimate message with some spam words, but it is not spam."
    };
    int num_messages = sizeof(messages) / sizeof(char *);

    // Test each message
    for (int i = 0; i < num_messages; i++) {
        // Check if the message is spam
        int is_spam_result = is_spam(messages[i], spam_words, num_spam_words);

        // Print the result
        printf("Message %d: %s\n", i + 1, is_spam_result ? "Spam" : "Not spam");
    }
}

// Create a main function to run the program
int main() {
    // Test the spam detection system
    test_spam_detection_system();

    return 0;
}