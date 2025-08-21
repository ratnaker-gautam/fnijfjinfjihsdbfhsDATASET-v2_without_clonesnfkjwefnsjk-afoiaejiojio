//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

// Array of positive and negative words
const char *positive_words[POSITIVE_WORDS] = {
    "happy", "joyful", "great", "fantastic", "excellent"
};

const char *negative_words[NEGATIVE_WORDS] = {
    "sad", "terrible", "horrible", "bad", "awful"
};

// Function prototypes
void analyze_sentiment(const char *text);
int is_positive_word(const char *word);
int is_negative_word(const char *word);

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Welcome to the Enthusiastic Sentiment Analyzer!\n");
    printf("Please enter a sentence to analyze: ");

    // Read user input
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = 0; // Remove trailing newline

    // Analyze the sentiment of the text
    analyze_sentiment(text);

    return 0;
}

// Analyze sentiment based on positive and negative word counts
void analyze_sentiment(const char *text) {
    int positive_count = 0;
    int negative_count = 0;

    // Tokenize the text into words
    char temp_text[MAX_TEXT_LENGTH];
    strcpy(temp_text, text);
    
    char *word = strtok(temp_text, " ");
    while (word != NULL) {
        if (is_positive_word(word)) {
            positive_count++;
        } else if (is_negative_word(word)) {
            negative_count++;
        }
        word = strtok(NULL, " ");
    }

    // Determine overall sentiment
    printf("Analyzing...\n");

    if (positive_count > negative_count) {
        printf("The sentiment is: 😊 Positive! (Positive words: %d / Negative words: %d)\n", positive_count, negative_count);
    } else if (negative_count > positive_count) {
        printf("The sentiment is: 😢 Negative! (Positive words: %d / Negative words: %d)\n", positive_count, negative_count);
    } else {
        printf("The sentiment is: 😐 Neutral! (Positive words: %d / Negative words: %d)\n", positive_count, negative_count);
    }
}

// Check if the word is in the list of positive words
int is_positive_word(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strcasecmp(word, positive_words[i]) == 0) {
            return 1; // Return true if found
        }
    }
    return 0; // Return false if not found
}

// Check if the word is in the list of negative words
int is_negative_word(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strcasecmp(word, negative_words[i]) == 0) {
            return 1; // Return true if found
        }
    }
    return 0; // Return false if not found
}