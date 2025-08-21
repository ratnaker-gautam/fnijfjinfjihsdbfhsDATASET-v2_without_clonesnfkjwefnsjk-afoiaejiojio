//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defining maximum size for text input and dictionaries
#define MAX_TEXT_SIZE 1000
#define MAX_WORD_SIZE 100
#define DICTIONARY_SIZE 100

// Structure to hold sentiment words
typedef struct {
    char word[MAX_WORD_SIZE];
    int sentiment; // 1 for positive, -1 for negative
} SentimentWord;

// Example sentiment dictionaries
SentimentWord positiveWords[DICTIONARY_SIZE] = {
    {"happy", 1}, {"great", 1}, {"awesome", 1}, {"fantastic", 1}, {"love", 1},
    {"fun", 1}, {"wonderful", 1}, {"amazing", 1}, {"excellent", 1}, {"joyful", 1}
};

SentimentWord negativeWords[DICTIONARY_SIZE] = {
    {"sad", -1}, {"bad", -1}, {"terrible", -1}, {"awful", -1}, {"hate", -1},
    {"disappointing", -1}, {"boring", -1}, {"horrible", -1}, {"wretched", -1}, {"dismal", -1}
};

// Function to find the sentiment of the text
int analyzeSentiment(char *text) {
    int score = 0;
    char *token = strtok(text, " "); // Tokenize the text by spaces

    while (token != NULL) {
        // Check for positive words
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, positiveWords[i].word) == 0) {
                score++;
                break; // If found, move to the next token
            }
        }
        
        // Check for negative words
        for (int i = 0; i < DICTIONARY_SIZE; i++) {
            if (strcmp(token, negativeWords[i].word) == 0) {
                score--;
                break; // If found, move to the next token
            }
        }
        
        token = strtok(NULL, " "); // Get the next token
    }
    
    return score; // Return the final sentiment score
}

int main() {
    char text[MAX_TEXT_SIZE];

    // Surprising user prompt
    printf("🥳 Welcome to the Sentiment Analysis Tool! 🎉\n");
    printf("💬 Please enter a sentence for sentiment analysis (max 1000 characters):\n");

    // Getting user input
    fgets(text, MAX_TEXT_SIZE, stdin);
    
    // Remove trailing newline character if present
    text[strcspn(text, "\n")] = 0;

    // Analyze sentiment
    int sentimentScore = analyzeSentiment(text);

    // Unexpected outcomes based on sentiment score!
    printf("🧐 Analyzing your sentiment...\n");
    
    if (sentimentScore > 0) {
        printf("🎉 Wow! Your text has a Positive sentiment score of: %d\n", sentimentScore);
        printf("😊 Keep spreading the joy! ✨\n");
    } else if (sentimentScore < 0) {
        printf("😢 Oh no! Your text has a Negative sentiment score of: %d\n", sentimentScore);
        printf("😱 Don't worry, brighter days are ahead! 🌈\n");
    } else {
        printf("😲 Hmm! Your text has a Neutral sentiment score of: %d\n", sentimentScore);
        printf("🤔 It’s an interesting mix of emotions!\n");
    }

    return 0; // End of the program
}