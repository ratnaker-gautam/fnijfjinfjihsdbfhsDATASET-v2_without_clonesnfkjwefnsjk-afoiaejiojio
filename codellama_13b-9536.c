//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: relaxed
// Sentiment Analysis Tool

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100

// Function to calculate the sentiment score of a sentence
int calculate_sentiment(char* sentence) {
    int score = 0;
    char* token;
    char* delimiters = " .,!?;:";

    // Tokenize the sentence
    token = strtok(sentence, delimiters);

    // Loop through each token and calculate the sentiment score
    while (token != NULL) {
        // Check if the token is a positive word
        if (strcmp(token, "good") == 0 || strcmp(token, "happy") == 0 || strcmp(token, "exciting") == 0) {
            score += 1;
        }
        // Check if the token is a negative word
        else if (strcmp(token, "bad") == 0 || strcmp(token, "sad") == 0 || strcmp(token, "boring") == 0) {
            score -= 1;
        }
        // Get the next token
        token = strtok(NULL, delimiters);
    }

    return score;
}

// Function to print the sentiment analysis result
void print_result(char* sentence, int score) {
    if (score > 0) {
        printf("The sentiment of the sentence is positive.\n");
    }
    else if (score < 0) {
        printf("The sentiment of the sentence is negative.\n");
    }
    else {
        printf("The sentiment of the sentence is neutral.\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int score;

    // Get the sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Calculate the sentiment score of the sentence
    score = calculate_sentiment(sentence);

    // Print the sentiment analysis result
    print_result(sentence, score);

    return 0;
}