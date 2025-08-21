//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a review and the number of words in the lexicon
#define MAX_REVIEW_LENGTH 512
#define LEXICON_SIZE 5

// Structure to hold word and corresponding sentiment score
typedef struct {
    char word[20];
    int score;
} LexiconEntry;

// Define a sample lexicon for sentiment analysis
LexiconEntry lexicon[LEXICON_SIZE] = {
    {"good", 2},
    {"great", 3},
    {"bad", -2},
    {"terrible", -3},
    {"average", 0}
};

// Function to normalize a string to lower case
void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to analyze sentiment of a given review
int analyze_sentiment(const char *review) {
    char temp_review[MAX_REVIEW_LENGTH];
    strcpy(temp_review, review);
    
    // Normalize the review
    to_lower(temp_review);
    
    // Tokenize the review to extract words
    char *token = strtok(temp_review, " ");
    int total_score = 0;

    // Check each word against the lexicon
    while (token != NULL) {
        for (int i = 0; i < LEXICON_SIZE; i++) {
            if (strcmp(token, lexicon[i].word) == 0) {
                total_score += lexicon[i].score;
                break; // Break since word found in lexicon
            }
        }
        token = strtok(NULL, " ");
    }
    
    return total_score; // Return the total sentiment score
}

// Function to print sentiment analysis result
void print_sentiment_result(int score) {
    if (score > 0) {
        printf("The sentiment of the review is positive (Score: %d)\n", score);
    } else if (score < 0) {
        printf("The sentiment of the review is negative (Score: %d)\n", score);
    } else {
        printf("The sentiment of the review is neutral (Score: %d)\n", score);
    }
}

int main() {
    char review[MAX_REVIEW_LENGTH];
    
    // Receive input review from user
    printf("Please enter a review (max %d characters): ", MAX_REVIEW_LENGTH - 1);
    fgets(review, sizeof(review), stdin);
    
    // Remove newline character from the end of the review if present
    review[strcspn(review, "\n")] = 0;

    // Perform sentiment analysis
    int sentiment_score = analyze_sentiment(review);
    
    // Print the results
    print_sentiment_result(sentiment_score);
    
    return 0;
}