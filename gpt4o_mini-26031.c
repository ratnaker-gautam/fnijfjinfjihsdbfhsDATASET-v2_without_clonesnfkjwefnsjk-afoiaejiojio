//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a sentence and the number of sentiment words we can track
#define MAX_SENTENCE_LENGTH 1000
#define SENTIMENT_WORDS 10

// A structure to hold sentiment words and their associated scores
typedef struct {
    char word[20];
    int score;  // Positive score = +1, Negative score = -1
} SentimentWord;

// Global array to hold positive and negative sentiment words
SentimentWord sentiment[SENTIMENT_WORDS] = {
    {"happy", 1},
    {"joy", 1},
    {"great", 1},
    {"love", 1},
    {"awesome", 1},
    {"sad", -1},
    {"hate", -1},
    {"terrible", -1},
    {"angry", -1},
    {"disappointed", -1}
};

// Function to analyze sentiment of a given sentence
int analyzeSentiment(const char* sentence) {
    int score = 0;
    
    // Split the sentence into words
    char *token;
    char *strCopy = strdup(sentence);
    token = strtok(strCopy, " ");
    
    // Check each word against our sentiment words
    while (token != NULL) {
        for (int i = 0; i < SENTIMENT_WORDS; i++) {
            if (strcasecmp(token, sentiment[i].word) == 0) {
                score += sentiment[i].score;
                break;  // No need to continue checking after a match
            }
        }
        token = strtok(NULL, " ");
    }
    
    free(strCopy);
    return score;
}

// Function to analyze and print sentiment in a puzzle format
void printSentimentAnalysis(const char* sentence) {
    int score = analyzeSentiment(sentence);
    
    printf("Your sentence is: \"%s\"\n", sentence);
    printf("Sentiment score: %d\n", score);
    
    if (score > 0) {
        printf("This sentence feels positive! 🌞\n");
    } else if (score < 0) {
        printf("This sentence feels negative! 🌧️\n");
    } else {
        printf("This sentence is neutral! 🤔\n");
    }
}

int main() {
    // A puzzling adventure begins
    char sentence[MAX_SENTENCE_LENGTH];
    
    printf("Welcome to the Sentiment Analysis Adventure! 🎢\n");
    printf("Please enter a sentence (max %d characters):\n", MAX_SENTENCE_LENGTH - 1);
    
    // Get user input
    if (fgets(sentence, MAX_SENTENCE_LENGTH, stdin) != NULL) {
        size_t len = strlen(sentence);
        
        // Removing newline character if present
        if (len > 0 && sentence[len - 1] == '\n') {
            sentence[len - 1] = '\0';
        }
        
        // Analyze and print the sentiment of the sentence
        printSentimentAnalysis(sentence);
    } else {
        printf("Error reading input!\n");
    }
    
    printf("Thank you for playing! 🎉\n");
    return 0;
}