//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: interoperable
/*
 * Unique C Sentiment Analysis Tool
 *
 * Usage: ./sentiment_analysis.c <text>
 *
 * This program takes a piece of text as input and analyzes its sentiment,
 * returning a sentiment score in the range of -1 to 1.
 *
 * The sentiment score is calculated based on the frequency of positive
 * and negative words in the text.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define POSITIVE_WORDS_FILE "positive_words.txt"
#define NEGATIVE_WORDS_FILE "negative_words.txt"

// Function to calculate sentiment score from text
double calculate_sentiment(char *text) {
    double sentiment_score = 0.0;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    // Open files with positive and negative words
    FILE *positive_words_file = fopen(POSITIVE_WORDS_FILE, "r");
    FILE *negative_words_file = fopen(NEGATIVE_WORDS_FILE, "r");

    // Read lines from files and split into words
    while ((read = getline(&line, &len, positive_words_file)) != -1) {
        char *word = strtok(line, " \n");
        while (word != NULL) {
            if (strstr(text, word) != NULL) {
                sentiment_score += 0.2;
            }
            word = strtok(NULL, " \n");
        }
    }

    while ((read = getline(&line, &len, negative_words_file)) != -1) {
        char *word = strtok(line, " \n");
        while (word != NULL) {
            if (strstr(text, word) != NULL) {
                sentiment_score -= 0.2;
            }
            word = strtok(NULL, " \n");
        }
    }

    // Close files
    fclose(positive_words_file);
    fclose(negative_words_file);

    // Return sentiment score
    return sentiment_score;
}

int main(int argc, char *argv[]) {
    // Check if correct number of arguments are passed
    if (argc != 2) {
        printf("Usage: ./sentiment_analysis.c <text>\n");
        return 1;
    }

    // Get text from argument
    char *text = argv[1];

    // Calculate sentiment score
    double sentiment_score = calculate_sentiment(text);

    // Print sentiment score
    printf("Sentiment score: %.2f\n", sentiment_score);

    return 0;
}