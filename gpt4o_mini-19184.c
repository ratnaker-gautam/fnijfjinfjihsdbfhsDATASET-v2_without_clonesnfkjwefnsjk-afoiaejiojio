//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Maximum number of words and length of input
#define MAX_WORDS 100
#define MAX_WORD_LEN 20

// Arrays to hold positive and negative words
const char *positive_words[] = {"happy", "good", "excellent", "great", "love", "joyful", "amazing", "wonderful"};
const char *negative_words[] = {"sad", "bad", "terrible", "hate", "angry", "awful", "hateful", "horrible"};

int analyze_sentiment(char *input);

int main() {
    char input[256];
    
    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a sentence or a phrase (max 256 characters):\n");
    
    // Get input from user
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Analyze sentiment
    int score = analyze_sentiment(input);
    
    // Display sentiment results based on score
    if (score > 0) {
        printf("Sentiment Analysis Result: Positive Sentiment (Score: %d)\n", score);
    } else if (score < 0) {
        printf("Sentiment Analysis Result: Negative Sentiment (Score: %d)\n", score);
    } else {
        printf("Sentiment Analysis Result: Neutral Sentiment (Score: %d)\n", score);
    }
    
    return 0;
}

// Function to analyze the sentiment of the input string
int analyze_sentiment(char *input) {
    // Variables for positive and negative scores
    int positive_score = 0;
    int negative_score = 0;
    
    // Tokenize the input string into words
    char *token = strtok(input, " ");
    while (token != NULL) {
        // Check if the word is positive
        for (int i = 0; i < sizeof(positive_words) / sizeof(positive_words[0]); i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                positive_score++;
                break;
            }
        }
        
        // Check if the word is negative
        for (int i = 0; i < sizeof(negative_words) / sizeof(negative_words[0]); i++) {
            if (strcmp(token, negative_words[i]) == 0) {
                negative_score++;
                break;
            }
        }
        
        // Move to the next word
        token = strtok(NULL, " ");
    }
    
    // Calculate total score based on positive and negative counts
    return positive_score - negative_score;
}