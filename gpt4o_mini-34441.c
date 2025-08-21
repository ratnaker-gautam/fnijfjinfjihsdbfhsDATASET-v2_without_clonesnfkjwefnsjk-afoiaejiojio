//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 100
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

// Predefined lists of positive and negative words
const char *positiveWords[POSITIVE_WORDS_COUNT] = {
    "happy", "joy", "excellent", "great", "love"
};

const char *negativeWords[NEGATIVE_WORDS_COUNT] = {
    "sad", "terrible", "hate", "bad", "angry"
};

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to analyze sentiment based on positive and negative words
void analyzeSentiment(char *input) {
    char *token;
    int positiveCount = 0, negativeCount = 0;

    // Tokenize the input string by spaces
    token = strtok(input, " ");
    while (token != NULL) {
        // Convert token to lowercase for comparison
        char lowerToken[MAX_LENGTH];
        strcpy(lowerToken, token);
        toLowerCase(lowerToken);

        // Check if the token is in the list of positive words
        for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
            if (strcmp(lowerToken, positiveWords[i]) == 0) {
                positiveCount++;
                break;
            }
        }

        // Check if the token is in the list of negative words
        for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
            if (strcmp(lowerToken, negativeWords[i]) == 0) {
                negativeCount++;
                break;
            }
        }

        token = strtok(NULL, " ");
    }

    // Basic sentiment analysis output
    printf("Positive words count: %d\n", positiveCount);
    printf("Negative words count: %d\n", negativeCount);

    if (positiveCount > negativeCount) {
        printf("Overall sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}

int main() {
    char input[MAX_LENGTH * MAX_WORDS];

    printf("Enter a sentence for sentiment analysis (max %d characters):\n", MAX_LENGTH * MAX_WORDS);
    fgets(input, sizeof(input), stdin);

    // Remove the newline character from fgets
    input[strcspn(input, "\n")] = 0;

    // Analyze the sentiment of the input string
    analyzeSentiment(input);

    return 0;
}