//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_INPUT_LENGTH 1000
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

const char *positiveWords[POSITIVE_WORDS_COUNT] = {
    "good", "happy", "love", "great", "excellent"
};

const char *negativeWords[NEGATIVE_WORDS_COUNT] = {
    "bad", "sad", "hate", "terrible", "awful"
};

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int isPositiveWord(char *word) {
    for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1; // Found a positive word
        }
    }
    return 0; // Not a positive word
}

int isNegativeWord(char *word) {
    for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1; // Found a negative word
        }
    }
    return 0; // Not a negative word
}

void analyzeSentiment(const char *input) {
    int positiveCount = 0;
    int negativeCount = 0;

    char *inputCopy = strdup(input);
    char *token = strtok(inputCopy, " ,.!?;:");

    while (token != NULL) {
        toLowercase(token);
        if (isPositiveWord(token)) {
            positiveCount++;
        } else if (isNegativeWord(token)) {
            negativeCount++;
        }
        token = strtok(NULL, " ,.!?;:");
    }

    free(inputCopy);

    printf("Sentiment Analysis Result:\n");
    printf("Positive words: %d\n", positiveCount);
    printf("Negative words: %d\n", negativeCount);
    
    if (positiveCount > negativeCount) {
        printf("Overall sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Enter text for sentiment analysis: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
    
    analyzeSentiment(input);

    return 0;
}