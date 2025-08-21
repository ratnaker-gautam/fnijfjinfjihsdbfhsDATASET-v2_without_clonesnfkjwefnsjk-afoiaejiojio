//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

// Array of common spam words
char *spam_words[] = {"free", "money", "click", "offer", "win", "prize", "guarantee", "limited", "urgent", "act now"};
int num_spam_words = sizeof(spam_words) / sizeof(char *);

// Array of common non-spam words
char *non_spam_words[] = {"the", "of", "and", "a", "to", "in", "is", "you", "that", "it"};
int num_non_spam_words = sizeof(non_spam_words) / sizeof(char *);

// Function to check if a word is in a given array of words
int in_array(char *word, char **words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word, words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to calculate the spam score of a message
int spam_score(char *message) {
    int score = 0;

    // Tokenize the message into words
    char *words[MAX_WORDS];
    char *word = strtok(message, " ,.-?!");
    int num_words = 0;
    while (word != NULL && num_words < MAX_WORDS) {
        words[num_words++] = word;
        word = strtok(NULL, " ,.-?!");
    }

    // Calculate the spam score by counting the number of spam words in the message
    for (int i = 0; i < num_words; i++) {
        if (in_array(words[i], spam_words, num_spam_words)) {
            score++;
        }
    }

    // Subtract the number of non-spam words in the message from the spam score
    for (int i = 0; i < num_words; i++) {
        if (in_array(words[i], non_spam_words, num_non_spam_words)) {
            score--;
        }
    }

    return score;
}

// Function to classify a message as spam or non-spam
int classify_message(char *message) {
    int score = spam_score(message);

    // If the spam score is greater than 0, the message is classified as spam
    if (score > 0) {
        return 1;
    }

    // Otherwise, the message is classified as non-spam
    else {
        return 0;
    }
}

int main() {
    // Get the message from the user
    char message[1000];
    printf("Enter the message: ");
    fgets(message, 1000, stdin);

    // Classify the message as spam or non-spam
    int is_spam = classify_message(message);

    // Print the result
    if (is_spam) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}