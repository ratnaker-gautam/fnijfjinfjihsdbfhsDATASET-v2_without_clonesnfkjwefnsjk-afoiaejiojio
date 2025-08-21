//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define POSITIVE_WORDS 7
#define NEGATIVE_WORDS 7

// Array of positive words
const char *positiveWords[POSITIVE_WORDS] = {
    "happy", "love", "joy", "wonderful", "excellent", "fantastic", "great"
};

// Array of negative words
const char *negativeWords[NEGATIVE_WORDS] = {
    "sad", "hate", "terrible", "bad", "awful", "horrible", "worst"
};

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to analyze sentiment
void analyzeSentiment(char *text, int *positiveCount, int *negativeCount) {
    char *token = strtok(text, " ");
    while (token != NULL) {
        for (int i = 0; i < POSITIVE_WORDS; i++) {
            if (strcmp(token, positiveWords[i]) == 0) {
                (*positiveCount)++;
            }
        }
        for (int i = 0; i < NEGATIVE_WORDS; i++) {
            if (strcmp(token, negativeWords[i]) == 0) {
                (*negativeCount)++;
            }
        }
        token = strtok(NULL, " ");  // Move to the next word
    }
}

// Function to display the sentiment result
void displayResult(int positiveCount, int negativeCount) {
    printf("\nSentiment Analysis Result:\n");
    printf("Positive Words Count: %d\n", positiveCount);
    printf("Negative Words Count: %d\n", negativeCount);
    
    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

// Main function to run the sentiment analysis tool
int main() {
    char text[MAX_LENGTH];
    int positiveCount = 0, negativeCount = 0;

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a sentence (max 1000 characters):\n");
    fgets(text, MAX_LENGTH, stdin); // Get user input
    text[strcspn(text, "\n")] = 0; // Remove trailing newline character

    toLowerCase(text); // Convert to lowercase for comparison

    analyzeSentiment(text, &positiveCount, &negativeCount);
    displayResult(positiveCount, negativeCount);

    printf("\nThank you for using the Sentiment Analysis Tool. Goodbye!\n");
    return 0;
}