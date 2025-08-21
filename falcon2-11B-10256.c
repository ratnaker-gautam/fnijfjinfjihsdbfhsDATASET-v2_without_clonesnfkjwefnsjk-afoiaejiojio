//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Define the sentiment scores
#define POSITIVE_SCORE 2
#define NEUTRAL_SCORE 1
#define NEGATIVE_SCORE 0

// Function to analyze sentiment of a given text
int sentiment_analysis(char* text) {
    // Initialize sentiment score
    int sentiment_score = NEUTRAL_SCORE;

    // Convert text to lowercase
    char* lowercase_text = (char*) calloc(strlen(text) + 1, sizeof(char));
    strcpy(lowercase_text, text);
    for (int i = 0; i < strlen(lowercase_text); i++) {
        lowercase_text[i] = tolower(lowercase_text[i]);
    }

    // Count positive and negative words
    int positive_words = 0;
    int negative_words = 0;
    for (int i = 0; i < strlen(lowercase_text); i++) {
        char current_word[10];
        strncpy(current_word, lowercase_text + i, 9);
        current_word[9] = '\0';
        if (strstr(current_word, "positive")!= NULL) {
            positive_words++;
        } else if (strstr(current_word, "negative")!= NULL) {
            negative_words++;
        }
    }

    // Update sentiment score based on word counts
    if (positive_words > negative_words) {
        sentiment_score = POSITIVE_SCORE;
    } else if (negative_words > positive_words) {
        sentiment_score = NEGATIVE_SCORE;
    }

    // Free allocated memory
    free(lowercase_text);

    return sentiment_score;
}

// Function to print sentiment score
void print_sentiment_score(int sentiment_score) {
    if (sentiment_score == POSITIVE_SCORE) {
        printf("Positive\n");
    } else if (sentiment_score == NEUTRAL_SCORE) {
        printf("Neutral\n");
    } else if (sentiment_score == NEGATIVE_SCORE) {
        printf("Negative\n");
    }
}

// Main function
int main() {
    char* text = "This is a sample text for sentiment analysis.";
    int sentiment_score = sentiment_analysis(text);
    print_sentiment_score(sentiment_score);

    return 0;
}