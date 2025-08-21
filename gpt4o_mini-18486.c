//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200
#define POSITIVE_WORD_COUNT 7
#define NEGATIVE_WORD_COUNT 7

// List of positive and negative words
const char *positive_words[POSITIVE_WORD_COUNT] = {
    "happy", "good", "great", "fantastic", "love", "wonderful", "excellent"
};

const char *negative_words[NEGATIVE_WORD_COUNT] = {
    "sad", "bad", "terrible", "horrible", "hate", "awful", "worst"
};

// Function prototypes
void to_lower_case(char *str);
void analyze_sentiment(const char *text);
int count_sentiment_words(const char *text, const char **words_list, int words_count);

int main() {
    char input_text[MAX_TEXT_LENGTH];

    printf("Welcome to the Simple Sentiment Analysis Tool!\n");
    printf("Please enter your text (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    
    // Read input text
    if (fgets(input_text, MAX_TEXT_LENGTH, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(input_text);
        if (len > 0 && input_text[len - 1] == '\n') {
            input_text[len - 1] = '\0';  
        }

        // Perform sentiment analysis
        analyze_sentiment(input_text);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}

// Function to convert a string to lowercase
void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to analyze sentiment of the text
void analyze_sentiment(const char *text) {
    int positive_count = count_sentiment_words(text, positive_words, POSITIVE_WORD_COUNT);
    int negative_count = count_sentiment_words(text, negative_words, NEGATIVE_WORD_COUNT);

    printf("Sentiment Analysis Results:\n");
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

// Function to count sentiment words in a text
int count_sentiment_words(const char *text, const char **words_list, int words_count) {
    int count = 0;
    char *text_copy = strdup(text);
    char *token = strtok(text_copy, " ");
    
    while (token != NULL) {
        to_lower_case(token);
        for (int i = 0; i < words_count; i++) {
            if (strcmp(token, words_list[i]) == 0) {
                count++;
                break; // Found a matching word, no need to check further
            }
        }
        token = strtok(NULL, " ");
    }

    free(text_copy);
    return count;
}