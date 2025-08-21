//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_INPUT_LENGTH 1000
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

// Function prototypes
void to_lowercase(char *str);
int count_sentiment(const char *input, const char *words[], int words_count);

int main() {
    // Predefined lists of positive and negative words
    const char *positive_words[POSITIVE_WORDS_COUNT] = {"happy", "joyful", "pleasant", "love", "wonderful"};
    const char *negative_words[NEGATIVE_WORDS_COUNT] = {"sad", "hate", "terrible", "angry", "horrible"};

    char user_input[MAX_INPUT_LENGTH];
    int positive_count = 0, negative_count = 0;

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter your text (max %d characters):\n", MAX_INPUT_LENGTH);
    
    // Read input from the user
    fgets(user_input, sizeof(user_input), stdin);
    
    // Sentiment analysis
    to_lowercase(user_input);
    
    positive_count = count_sentiment(user_input, positive_words, POSITIVE_WORDS_COUNT);
    negative_count = count_sentiment(user_input, negative_words, NEGATIVE_WORDS_COUNT);

    // Display results
    printf("Sentiment Analysis Results:\n");
    printf("Positive words found: %d\n", positive_count);
    printf("Negative words found: %d\n", negative_count);

    if (positive_count > negative_count) {
        printf("Overall Sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }

    return 0;
}

// Converts a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Counts occurrences of given words in the provided input text
int count_sentiment(const char *input, const char *words[], int words_count) {
    int count = 0;
    char *temp_input = strdup(input); // Duplicate input for tokenization
    char *token = strtok(temp_input, " \n");
    
    while (token != NULL) {
        for (int i = 0; i < words_count; i++) {
            if (strcmp(token, words[i]) == 0) {
                count++;
            }
        }
        token = strtok(NULL, " \n");
    }
    
    free(temp_input); // Free the duplicated input string
    return count;
}