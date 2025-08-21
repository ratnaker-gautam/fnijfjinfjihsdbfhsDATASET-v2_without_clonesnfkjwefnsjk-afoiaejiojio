//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 256
#define POSITIVE_WORDS 7
#define NEGATIVE_WORDS 7

// List of positive and negative keywords
const char *positive_keywords[POSITIVE_WORDS] = {"happy", "good", "great", "love", "amazing", "joy", "excellent"};
const char *negative_keywords[NEGATIVE_WORDS] = {"sad", "bad", "terrible", "hate", "awful", "bad", "worst"};

// Function to convert string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to analyze sentiment based on the keywords
int analyze_sentiment(const char *input) {
    int positive_count = 0;
    int negative_count = 0;

    // Tokenize the input string
    char *token = strtok(input, " ");
    while (token != NULL) {
        // Check for positive keywords
        for (int i = 0; i < POSITIVE_WORDS; i++) {
            if (strcmp(token, positive_keywords[i]) == 0) {
                positive_count++;
            }
        }

        // Check for negative keywords
        for (int i = 0; i < NEGATIVE_WORDS; i++) {
            if (strcmp(token, negative_keywords[i]) == 0) {
                negative_count++;
            }
        }

        // Get next token
        token = strtok(NULL, " ");
    }

    // Determine overall sentiment
    if (positive_count > negative_count) {
        return 1;  // Positive sentiment
    } else if (negative_count > positive_count) {
        return -1; // Negative sentiment
    } else {
        return 0;  // Neutral sentiment
    }
}

// Main function to run the sentiment analysis tool
int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a sentence (or type 'exit' to quit):\n");

    while (1) {
        // Get user input
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Sentiment Analysis Tool. Goodbye!\n");
            break;
        }

        // Convert input to lowercase
        to_lowercase(input);

        // Analyze the sentiment
        int sentiment = analyze_sentiment(input);
        
        if (sentiment == 1) {
            printf("Sentiment: Positive\n");
        } else if (sentiment == -1) {
            printf("Sentiment: Negative\n");
        } else {
            printf("Sentiment: Neutral\n");
        }
    }

    return 0;
}