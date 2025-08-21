//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

const char *positive_words[POSITIVE_WORDS_COUNT] = {"happy", "great", "excellent", "fantastic", "amazing"};
const char *negative_words[NEGATIVE_WORDS_COUNT] = {"sad", "terrible", "awful", "bad", "horrible"};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_positive(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_negative(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void analyze_sentiment(const char *input) {
    char *words[MAX_WORDS];
    int positive_count = 0;
    int negative_count = 0;

    char *token = strtok(input, " ");
    while (token != NULL) {
        char word[MAX_WORD_LENGTH];
        strncpy(word, token, MAX_WORD_LENGTH);
        word[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        to_lowercase(word);

        if (is_positive(word)) {
            positive_count++;
        } else if (is_negative(word)) {
            negative_count++;
        }

        token = strtok(NULL, " ");
    }

    printf("\nAnalysis Complete:\n");
    printf("Positive words: %d\n", positive_count);
    printf("Negative words: %d\n", negative_count);

    if (positive_count > negative_count) {
        printf("Overall Sentiment: Positive!\n");
    } else if (negative_count > positive_count) {
        printf("Overall Sentiment: Negative!\n");
    } else {
        printf("Overall Sentiment: Neutral!\n");
    }
}

int main() {
    char input[1000];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a sentence for sentiment analysis:\n");
    fgets(input, sizeof(input), stdin);

    // Remove the newline character from the input if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    analyze_sentiment(input);

    return 0;
}