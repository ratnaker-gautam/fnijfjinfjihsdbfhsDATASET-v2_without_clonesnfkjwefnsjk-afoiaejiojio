//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to analyze sentiment from the input text
void analyze_sentiment(char *input) {
    const char *positive_keywords[POSITIVE_WORDS] = {"happy", "good", "great", "love", "excellent"};
    const char *negative_keywords[NEGATIVE_WORDS] = {"sad", "bad", "terrible", "hate", "awful"};
    
    int positive_count = 0;
    int negative_count = 0;

    // Split the input string into words
    char *token = strtok(input, " ");
    while (token != NULL) {
        to_lowercase(token); // Convert token to lowercase for case-insensitive comparison
        
        // Check for positive keywords
        for (int i = 0; i < POSITIVE_WORDS; i++) {
            if (strcmp(token, positive_keywords[i]) == 0) {
                positive_count++;
                break; // Break since we found a match
            }
        }
        
        // Check for negative keywords
        for (int j = 0; j < NEGATIVE_WORDS; j++) {
            if (strcmp(token, negative_keywords[j]) == 0) {
                negative_count++;
                break; // Break since we found a match
            }
        }

        // Move to the next token
        token = strtok(NULL, " ");
    }

    // Determine overall sentiment
    if (positive_count > negative_count) {
        printf("Sentiment: Positive (Positive words: %d, Negative words: %d)\n", positive_count, negative_count);
    } else if (negative_count > positive_count) {
        printf("Sentiment: Negative (Positive words: %d, Negative words: %d)\n", positive_count, negative_count);
    } else {
        printf("Sentiment: Neutral (Positive words: %d, Negative words: %d)\n", positive_count, negative_count);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a sentence (up to %d characters):\n", MAX_INPUT_SIZE);
    
    // Read input from the user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the trailing newline character from fgets
        input[strcspn(input, "\n")] = 0;
        
        // Analyze the sentiment of the input
        analyze_sentiment(input);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}