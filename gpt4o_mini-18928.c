//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_TEXT_LENGTH 1000
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

// Function to convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to check and return the sentiment score of a word
int evaluateWordSentiment(char *word) {
    // Predefined positive and negative words for sentiment analysis
    char *positiveWords[POSITIVE_WORDS] = {"happy", "joy", "love", "excellent", "good"};
    char *negativeWords[NEGATIVE_WORDS] = {"sad", "hate", "bad", "terrible", "awful"};

    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1; // Positive sentiment
        }
    }
    
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return -1; // Negative sentiment
        }
    }
    
    return 0; // Neutral sentiment
}

// Function to analyze sentiment from input text
int analyzeSentiment(char *text) {
    char word[MAX_WORD_LENGTH];
    int score = 0;

    char *token = strtok(text, " ");
    while (token != NULL) {
        toLowerCase(token);
        int sentimentScore = evaluateWordSentiment(token);
        score += sentimentScore;
        token = strtok(NULL, " ");
    }

    return score;
}

// Function to display the result of sentiment analysis
void displaySentimentResults(int score) {
    if (score > 0) {
        printf("Overall Sentiment: Positive (%d)\n", score);
    } else if (score < 0) {
        printf("Overall Sentiment: Negative (%d)\n", score);
    } else {
        printf("Overall Sentiment: Neutral (%d)\n", score);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    
    printf("Enter a sentence for sentiment analysis:\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);
    
    // Remove newline character from input
    text[strcspn(text, "\n")] = 0;

    int sentimentScore = analyzeSentiment(text);
    displaySentimentResults(sentimentScore);
    
    return 0;
}