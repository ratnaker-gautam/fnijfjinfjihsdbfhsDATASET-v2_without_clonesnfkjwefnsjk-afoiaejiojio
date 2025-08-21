//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: random
/*
 * C Sentiment Analysis Tool
 *
 * This program takes a string as input and returns a sentiment score
 * based on the analysis of the input string.
 *
 * Author: [Your Name]
 * Date:   [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Sentiment score structure
typedef struct {
    int positive;
    int negative;
    int neutral;
} sentiment_score_t;

// Function to calculate sentiment score
sentiment_score_t calculate_sentiment_score(char *input) {
    sentiment_score_t score;
    score.positive = 0;
    score.negative = 0;
    score.neutral = 0;

    // Loop through each word in the input string
    char *word = strtok(input, " ");
    while (word != NULL) {
        // Check if the word is a positive word
        if (strcmp(word, "good") == 0 || strcmp(word, "great") == 0 || strcmp(word, "amazing") == 0) {
            score.positive++;
        }
        // Check if the word is a negative word
        else if (strcmp(word, "bad") == 0 || strcmp(word, "terrible") == 0 || strcmp(word, "awful") == 0) {
            score.negative++;
        }
        // Check if the word is a neutral word
        else if (strcmp(word, "okay") == 0 || strcmp(word, "meh") == 0 || strcmp(word, "neutral") == 0) {
            score.neutral++;
        }
        // Get the next word in the input string
        word = strtok(NULL, " ");
    }

    // Return the sentiment score
    return score;
}

// Function to print the sentiment score
void print_sentiment_score(sentiment_score_t score) {
    printf("Positive: %d\n", score.positive);
    printf("Negative: %d\n", score.negative);
    printf("Neutral: %d\n", score.neutral);
}

// Main function
int main() {
    // Get the input string
    char input[100];
    printf("Enter a string: ");
    fgets(input, 100, stdin);

    // Calculate the sentiment score
    sentiment_score_t score = calculate_sentiment_score(input);

    // Print the sentiment score
    print_sentiment_score(score);

    return 0;
}