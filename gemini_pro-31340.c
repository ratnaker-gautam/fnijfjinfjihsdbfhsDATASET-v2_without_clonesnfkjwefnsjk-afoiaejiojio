//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LEN 100

// Array of common spam words
const char *spam_words[] = {
    "free", "money", "win", "prize", "offer", "click", "here", "now", "urgent", "limited time"
};

// Function to check if a word is a spam word
int is_spam_word(const char *word) {
    for (int i = 0; i < sizeof(spam_words) / sizeof(spam_words[0]); i++) {
        if (strcmp(word, spam_words[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Function to calculate the spam score of a message
int calculate_spam_score(const char *message) {
    int score = 0;

    // Tokenize the message into words
    char *words[MAX_WORDS];
    int num_words = 0;
    char *token = strtok(message, " ");
    while (token != NULL && num_words < MAX_WORDS) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    // Check each word for spam
    for (int i = 0; i < num_words; i++) {
        if (is_spam_word(words[i])) {
            score++;
        }
    }

    return score;
}

// Function to determine if a message is spam
int is_spam(const char *message, int threshold) {
    int score = calculate_spam_score(message);
    return score >= threshold;
}

// Main function
int main() {
    // Get the message from the user
    char message[MAX_LEN];
    printf("Enter the message: ");
    fgets(message, MAX_LEN, stdin);

    // Calculate the spam score and print the result
    int score = calculate_spam_score(message);
    printf("Spam score: %d\n", score);

    // Determine if the message is spam and print the result
    int threshold = 5;
    int is_spam_result = is_spam(message, threshold);
    printf("Is spam: %s\n", is_spam_result ? "yes" : "no");

    return 0;
}