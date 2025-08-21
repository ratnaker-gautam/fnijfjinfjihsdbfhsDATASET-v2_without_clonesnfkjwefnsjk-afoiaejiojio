//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

const char* positive_words[POSITIVE_WORDS_COUNT] = {
    "happy", "joy", "love", "excellent", "good"
};

const char* negative_words[NEGATIVE_WORDS_COUNT] = {
    "sad", "hate", "bad", "terrible", "awful"
};

int is_positive(const char* word) {
    for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1; // word is positive
        }
    }
    return 0; // word is not positive
}

int is_negative(const char* word) {
    for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1; // word is negative
        }
    }
    return 0; // word is not negative
}

void analyze_sentiment(char* line) {
    char word[MAX_WORD_LENGTH];
    int positive_count = 0;
    int negative_count = 0;

    char* token = strtok(line, " ");
    while (token != NULL) {
        // Remove punctuation from word
        int j = 0;
        for (int i = 0; token[i] != '\0'; i++) {
            if (isalpha(token[i])) {
                word[j++] = token[i];
            }
        }
        word[j] = '\0'; // Null terminate

        if (is_positive(word)) {
            positive_count++;
        } else if (is_negative(word)) {
            negative_count++;
        }
        token = strtok(NULL, " ");
    }

    printf("Positive words: %d\n", positive_count);
    printf("Negative words: %d\n", negative_count);

    if (positive_count > negative_count) {
        printf("Overall sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}

int main() {
    char line[MAX_LINE_LENGTH];

    printf("Enter a line of text for sentiment analysis:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Remove newline character from the end if present
    line[strcspn(line, "\n")] = '\0';

    analyze_sentiment(line);

    return 0;
}