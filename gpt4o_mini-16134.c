//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 1024
#define MAX_WORD_SIZE 100
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

const char *positiveWords[POSITIVE_WORDS_COUNT] = {"happy", "joy", "love", "wonderful", "excellent"};
const char *negativeWords[NEGATIVE_WORDS_COUNT] = {"sad", "angry", "hate", "terrible", "awful"};

int isPositiveWord(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1; // Positive word found
        }
    }
    return 0; // Not a positive word
}

int isNegativeWord(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1; // Negative word found
        }
    }
    return 0; // Not a negative word
}

void analyzeSentiment(const char *input) {
    char *word;
    int positiveCount = 0;
    int negativeCount = 0;
    
    // Create a copy of the input to tokenize
    char *inputCopy = strdup(input);
    if (inputCopy == NULL) {
        fprintf(stderr, "Memory allocation error!\n");
        return;
    }

    // Tokenize the input string
    word = strtok(inputCopy, " ");
    while (word != NULL) {
        if (isPositiveWord(word)) {
            positiveCount++;
        } else if (isNegativeWord(word)) {
            negativeCount++;
        }
        word = strtok(NULL, " ");
    }

    // Display the results
    printf("Sentiment Analysis Results:\n");
    printf("Positive words count: %d\n", positiveCount);
    printf("Negative words count: %d\n", negativeCount);

    if (positiveCount > negativeCount) {
        printf("Overall sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }

    // Free the allocated memory
    free(inputCopy);
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a sentence for sentiment analysis:\n");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the trailing newline if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        analyzeSentiment(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
    }

    return 0;
}