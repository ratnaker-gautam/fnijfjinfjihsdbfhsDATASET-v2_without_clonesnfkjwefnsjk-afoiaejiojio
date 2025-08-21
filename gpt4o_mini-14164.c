//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_WORDS 100
#define NUM_SENTIMENT_CLASSES 3

// Sentiment classes
enum Sentiment { NEGATIVE, NEUTRAL, POSITIVE };

// Structure to hold a word and its sentiment score
typedef struct {
    char word[50];
    enum Sentiment sentiment;
} WordSentiment;

// Predefined sentiment dictionary
WordSentiment sentimentDictionary[] = {
    {"great", POSITIVE},
    {"happy", POSITIVE},
    {"awesome", POSITIVE},
    {"good", POSITIVE},
    {"love", POSITIVE},
    {"bad", NEGATIVE},
    {"horrible", NEGATIVE},
    {"sad", NEGATIVE},
    {"hate", NEGATIVE},
    {"okay", NEUTRAL},
    {"fine", NEUTRAL},
    {"meh", NEUTRAL}
};

// Function to load the sentiment words into a dictionary
int loadSentimentDictionary(WordSentiment *dictionary) {
    int size = sizeof(sentimentDictionary) / sizeof(sentimentDictionary[0]);
    for (int i = 0; i < size; i++) {
        dictionary[i] = sentimentDictionary[i];
    }
    return size;
}

// Function to analyze sentiment of a given text
enum Sentiment analyzeSentiment(char *text, WordSentiment *dictionary, int dictSize) {
    int sentimentScore = 0;
    char *token = strtok(text, " ");
    
    // Analyze each word in the input text
    while (token != NULL) {
        for (int i = 0; i < dictSize; i++) {
            if (strcasecmp(token, dictionary[i].word) == 0) {
                sentimentScore += (dictionary[i].sentiment == POSITIVE) ? 1 :
                                  (dictionary[i].sentiment == NEGATIVE) ? -1 : 0;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    // Determine the overall sentiment based on the score
    if (sentimentScore > 0) {
        return POSITIVE;
    } else if (sentimentScore < 0) {
        return NEGATIVE;
    } else {
        return NEUTRAL;
    }
}

// Function to display the result of the sentiment analysis
void displaySentimentResult(enum Sentiment sentiment) {
    switch (sentiment) {
        case POSITIVE:
            printf("Overall sentiment: Positive\n");
            break;
        case NEGATIVE:
            printf("Overall sentiment: Negative\n");
            break;
        case NEUTRAL:
        default:
            printf("Overall sentiment: Neutral\n");
            break;
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    WordSentiment sentimentDict[MAX_WORDS];
    int dictSize = loadSentimentDictionary(sentimentDict);

    printf("Enter text for sentiment analysis (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    fgets(text, MAX_TEXT_LENGTH, stdin);
    // Remove newline character if present
    text[strcspn(text, "\n")] = 0;

    // Perform sentiment analysis
    enum Sentiment result = analyzeSentiment(text, sentimentDict, dictSize);
    
    // Displaying the result
    displaySentimentResult(result);
    
    return 0;
}