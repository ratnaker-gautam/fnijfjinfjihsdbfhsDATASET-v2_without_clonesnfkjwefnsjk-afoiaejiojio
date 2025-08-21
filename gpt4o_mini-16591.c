//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a sentiment
typedef struct {
    char sentiment[20];
    int score;
} Sentiment;

// Function declarations
void analyzeSentiment(char* text);
int calculateScore(char* text, Sentiment* sentiments, int sentimentCount);

int main() {
    printf("Welcome to Sherlock's Sentiment Analysis Tool!\n\n");

    // A collection of sentiments
    Sentiment sentiments[] = {
        {"happy", 2},
        {"joy", 3},
        {"sad", -2},
        {"angry", -3},
        {"fear", -2},
        {"disgust", -1},
        {"surprise", 1},
        {"bored", -2},
        {"excited", 2},
        {"love", 4},
        {"hate", -4}
    };
    
    int sentimentCount = sizeof(sentiments) / sizeof(sentiments[0]);

    // A string to hold user input
    char inputText[256];

    // Prompt for user input
    printf("Please, describe your observations about the case: ");
    fgets(inputText, sizeof(inputText), stdin);

    // Analyze the sentiment of the provided text
    analyzeSentiment(inputText);

    return 0;
}

void analyzeSentiment(char* text) {
    // Expected sentiment words
    Sentiment sentiments[] = {
        {"happy", 2},
        {"joy", 3},
        {"sad", -2},
        {"angry", -3},
        {"fear", -2},
        {"disgust", -1},
        {"surprise", 1},
        {"bored", -2},
        {"excited", 2},
        {"love", 4},
        {"hate", -4}
    };

    int sentimentCount = sizeof(sentiments) / sizeof(sentiments[0]);
    int score = calculateScore(text, sentiments, sentimentCount);

    // Display the total score
    printf("The computed sentiment score is: %d\n", score);

    if (score > 0) {
        printf("The overall sentiment is positive and invigorating, akin to a bright day in London!\n");
    } else if (score < 0) {
        printf("Alas! The sentiment evokes a dreary cloud over the city, a lament of the soul!\n");
    } else {
        printf("A neutral state, neither delighted nor dismayed, like the foggy streets of Baker Street.\n");
    }
}

int calculateScore(char* text, Sentiment* sentiments, int sentimentCount) {
    int totalScore = 0;
    
    // Tokenize the input string
    char* token = strtok(text, " ,.!?");

    // Check for known sentiments in the text
    while (token != NULL) {
        for (int i = 0; i < sentimentCount; i++) {
            if (strcasecmp(token, sentiments[i].sentiment) == 0) {
                totalScore += sentiments[i].score;
                break; // Break to avoid counting the same word more than once
            }
        }
        // Proceed to the next token
        token = strtok(NULL, " ,.!?");
    }
    return totalScore;
}