//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

// Predefined lists of positive and negative words
const char *positive_words[POSITIVE_WORDS] = {
    "happy", "joy", "excellent", "fantastic", "love"
};

const char *negative_words[NEGATIVE_WORDS] = {
    "sad", "bad", "terrible", "hate", "angry"
};

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to count sentiment
void analyze_sentiment(char *input) {
    int positive_count = 0;
    int negative_count = 0;
    char *token;

    // Tokenize the input string
    token = strtok(input, " ,.\n");
    while (token != NULL) {
        to_lowercase(token);
        for (int i = 0; i < POSITIVE_WORDS; i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                positive_count++;
                break;
            }
        }
        
        for (int i = 0; i < NEGATIVE_WORDS; i++) {
            if (strcmp(token, negative_words[i]) == 0) {
                negative_count++;
                break;
            }
        }
        
        token = strtok(NULL, " ,.\n");
    }

    // Print the results
    printf("Positive words count: %d\n", positive_count);
    printf("Negative words count: %d\n", negative_count);
    
    if (positive_count > negative_count) {
        printf("Overall Sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

// Main function
int main() {
    char input[256];

    printf("Enter a sentence for sentiment analysis:\n");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        analyze_sentiment(input);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}