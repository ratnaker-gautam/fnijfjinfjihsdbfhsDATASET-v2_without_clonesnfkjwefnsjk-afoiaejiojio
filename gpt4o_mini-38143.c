//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 1000
#define POSITIVE_WORD_COUNT 6
#define NEGATIVE_WORD_COUNT 6

// Predefined lists of positive and negative words
const char *positive_words[POSITIVE_WORD_COUNT] = {"good", "happy", "excellent", "joy", "love", "great"};
const char *negative_words[NEGATIVE_WORD_COUNT] = {"bad", "sad", "terrible", "hate", "poor", "awful"};

// Function to evaluate sentiment of a given text
int evaluate_sentiment(const char *input) {
    int score = 0;
    
    // Split the input into words
    char *token = strtok((char *)input, " ");
    
    while (token != NULL) {
        // Check if the word is in the positive words list
        for (int i = 0; i < POSITIVE_WORD_COUNT; i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                score++; // Increase score for positive words
            }
        }

        // Check if the word is in the negative words list
        for (int j = 0; j < NEGATIVE_WORD_COUNT; j++) {
            if (strcmp(token, negative_words[j]) == 0) {
                score--; // Decrease score for negative words
            }
        }

        // Get the next word
        token = strtok(NULL, " ");
    }
    
    return score;
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Welcome to the Simple Sentiment Analysis Tool!\n");
    printf("Please enter a sentence or text to analyze sentiment:\n");

    // Read user input
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    // Remove the newline character if it exists
    input[strcspn(input, "\n")] = '\0';

    // Evaluate sentiment
    int sentiment_score = evaluate_sentiment(input);

    // Output the results
    printf("Sentiment Score: %d\n", sentiment_score);
    
    if (sentiment_score > 0) {
        printf("The sentiment of the text is Positive.\n");
    } else if (sentiment_score < 0) {
        printf("The sentiment of the text is Negative.\n");
    } else {
        printf("The sentiment of the text is Neutral.\n");
    }

    return 0;
}