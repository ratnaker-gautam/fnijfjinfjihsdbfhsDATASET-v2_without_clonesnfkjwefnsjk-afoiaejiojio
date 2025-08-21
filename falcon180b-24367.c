//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORDS_PER_MESSAGE 10
#define MAX_WORD_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

// Function to tokenize a message into words
void tokenize_message(char *message, char **words) {
    int i = 0;
    char *word = strtok(message, " \t\n\r\f");
    while (word!= NULL && i < WORDS_PER_MESSAGE) {
        words[i] = strdup(word);
        word = strtok(NULL, " \t\n\r\f");
        i++;
    }
}

// Function to count the frequency of each word in a message
void count_word_frequency(char **words, int num_words, int *frequencies) {
    for (int i = 0; i < num_words; i++) {
        frequencies[i] = 0;
    }
    for (int i = 0; i < num_words; i++) {
        frequencies[i]++;
    }
}

// Function to calculate the probability of a message being spam based on its word frequencies
double calculate_spam_probability(int *frequencies) {
    double spam_probability = 0.0;
    for (int i = 0; i < WORDS_PER_MESSAGE; i++) {
        if (frequencies[i] > 0) {
            spam_probability += log(frequencies[i]) / log(2.0);
        }
    }
    return spam_probability;
}

// Function to classify a message as spam or not spam based on its spam probability
int classify_message(double spam_probability) {
    if (spam_probability >= 0.5) {
        return 1; // Spam
    } else {
        return 0; // Not spam
    }
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    char *words[WORDS_PER_MESSAGE];

    // Read a message from standard input
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Tokenize the message into words
    tokenize_message(message, words);

    // Count the frequency of each word in the message
    int frequencies[WORDS_PER_MESSAGE];
    count_word_frequency(words, WORDS_PER_MESSAGE, frequencies);

    // Calculate the probability of the message being spam
    double spam_probability = calculate_spam_probability(frequencies);

    // Classify the message as spam or not spam
    int is_spam = classify_message(spam_probability);

    // Print the result
    if (is_spam) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }

    return 0;
}