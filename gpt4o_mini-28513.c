//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

// Simple list of positive and negative words
const char *positive_words[] = {
    "happy", "joy", "love", "excellent", "great", "fantastic", "good", "wonderful"
};

const char *negative_words[] = {
    "sad", "hate", "terrible", "bad", "awful", "horrible", "worst", "poor"
};

int is_positive_word(const char *word) {
    for (int i = 0; i < sizeof(positive_words) / sizeof(positive_words[0]); i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1; // Positive word found
        }
    }
    return 0; // Not a positive word
}

int is_negative_word(const char *word) {
    for (int i = 0; i < sizeof(negative_words) / sizeof(negative_words[0]); i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1; // Negative word found
        }
    }
    return 0; // Not a negative word
}

void analyze_sentiment(const char *input) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int total_words = 0;
    int positive_count = 0;
    int negative_count = 0;

    // Tokenizing the input string into words
    char *token = strtok((char *)input, " ");
    while (token != NULL) {
        if (total_words < MAX_WORDS) {
            strncpy(words[total_words], token, MAX_WORD_LENGTH);
            words[total_words][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
            total_words++;
        }
        token = strtok(NULL, " ");
    }

    // Counting positive and negative words
    for (int i = 0; i < total_words; i++) {
        if (is_positive_word(words[i])) {
            positive_count++;
        } else if (is_negative_word(words[i])) {
            negative_count++;
        }
    }

    // Output the results
    printf("Total Words: %d\n", total_words);
    printf("Positive Words: %d\n", positive_count);
    printf("Negative Words: %d\n", negative_count);

    if (positive_count > negative_count) {
        printf("Overall Sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main() {
    char input[1024];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a sentence (max 1024 characters):\n");

    // Reading the user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = '\0'; // Remove newline character
        analyze_sentiment(input);
    } else {
        printf("Error reading input!\n");
    }

    return 0;
}